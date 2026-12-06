#include <gtest/gtest.h>

#include "data_sources/polling_data_source.hpp"

#include <launchdarkly/config/client.hpp>
#include <launchdarkly/config/shared/defaults.hpp>
#include <launchdarkly/context_builder.hpp>
#include <launchdarkly/logging/console_backend.hpp>

#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/read_until.hpp>
#include <boost/asio/streambuf.hpp>
#include <boost/asio/write.hpp>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace launchdarkly;
using namespace launchdarkly::client_side;
using namespace launchdarkly::client_side::data_sources;

namespace {

class CountingSink : public IDataSourceUpdateSink {
   public:
    void Init(Context const&,
              std::unordered_map<std::string, ItemDescriptor>) override {
        init_count_++;
    }
    void Upsert(Context const&, std::string, ItemDescriptor) override {}
    void Apply(Context const&, FlagChangeSet, bool) override {}

    std::atomic<int> init_count_{0};
};

struct CannedResponse {
    int status;
    std::string reason;
    std::string etag;
    std::string body;
};

/**
 * Minimal blocking HTTP server on the loopback interface. It answers the
 * N-th request with the N-th canned response and records whether each
 * request carried an If-None-Match header.
 */
class LocalServer {
   public:
    explicit LocalServer(std::vector<CannedResponse> responses)
        : responses_(std::move(responses)),
          acceptor_(ioc_,
                    boost::asio::ip::tcp::endpoint(
                        boost::asio::ip::make_address("127.0.0.1"), 0)) {
        thread_ = std::thread([this] { Serve(); });
    }

    ~LocalServer() {
        stop_ = true;
        // Unblock accept() with a throwaway connection.
        try {
            boost::asio::io_context ioc;
            boost::asio::ip::tcp::socket s(ioc);
            s.connect(acceptor_.local_endpoint());
        } catch (...) {
        }
        thread_.join();
    }

    std::string Url() const {
        return "http://127.0.0.1:" +
               std::to_string(acceptor_.local_endpoint().port());
    }

    std::vector<bool> IfNoneMatchSeen() {
        std::lock_guard<std::mutex> lock(mutex_);
        return if_none_match_;
    }

   private:
    void Serve() {
        size_t index = 0;
        while (!stop_) {
            boost::asio::ip::tcp::socket socket(ioc_);
            boost::system::error_code ec;
            acceptor_.accept(socket, ec);
            if (ec || stop_) {
                return;
            }
            boost::asio::streambuf buf;
            boost::asio::read_until(socket, buf, "\r\n\r\n", ec);
            if (ec) {
                continue;
            }
            std::string request(boost::asio::buffers_begin(buf.data()),
                                boost::asio::buffers_end(buf.data()));
            std::transform(request.begin(), request.end(), request.begin(),
                           [](unsigned char c) { return std::tolower(c); });
            {
                std::lock_guard<std::mutex> lock(mutex_);
                if_none_match_.push_back(request.find("if-none-match:") !=
                                         std::string::npos);
            }
            auto const& r = responses_[std::min(index, responses_.size() - 1)];
            index++;
            std::string out = "HTTP/1.1 " + std::to_string(r.status) + " " +
                              r.reason + "\r\n";
            if (!r.etag.empty()) {
                out += "ETag: " + r.etag + "\r\n";
            }
            out += "Content-Type: application/json\r\n";
            out += "Content-Length: " + std::to_string(r.body.size()) + "\r\n";
            out += "Connection: close\r\n\r\n" + r.body;
            boost::asio::write(socket, boost::asio::buffer(out), ec);
            socket.shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);
        }
    }

    std::vector<CannedResponse> responses_;
    boost::asio::io_context ioc_;
    boost::asio::ip::tcp::acceptor acceptor_;
    std::thread thread_;
    std::atomic<bool> stop_{false};
    std::mutex mutex_;
    std::vector<bool> if_none_match_;
};

}  // namespace

struct PollingRun {
    int init_count;
    std::vector<bool> if_none_match;
};

// Polls the canned responses in order until `requests` requests have been seen.
static PollingRun RunPolling(std::vector<CannedResponse> responses,
                             size_t requests) {
    LocalServer server(std::move(responses));

    auto logger = Logger(std::make_shared<logging::ConsoleBackend>("test"));
    auto endpoints = client_side::EndpointsBuilder()
                         .PollingBaseUrl(server.Url())
                         .StreamingBaseUrl(server.Url())
                         .EventsBaseUrl(server.Url())
                         .Build();
    EXPECT_TRUE(endpoints);

    config::shared::built::DataSourceConfig<config::shared::ClientSDK> ds_config{
        config::shared::built::PollingConfig<config::shared::ClientSDK>{
            std::chrono::seconds(1), "/msdk/evalx/contexts",
            "/msdk/evalx/context", std::chrono::seconds(0)},
        false, false};

    boost::asio::io_context ioc;
    CountingSink sink;
    DataSourceStatusManager status_manager;
    auto source = std::make_shared<PollingDataSource>(
        *endpoints, ds_config,
        config::shared::Defaults<config::shared::ClientSDK>::HttpProperties(),
        ioc.get_executor(), ContextBuilder().Kind("user", "key").Build(), sink,
        status_manager, logger);
    source->Start();

    auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while (server.IfNoneMatchSeen().size() < requests &&
           std::chrono::steady_clock::now() < deadline) {
        ioc.run_for(std::chrono::milliseconds(100));
    }

    source->ShutdownAsync([] {});
    ioc.poll();

    return {sink.init_count_.load(), server.IfNoneMatchSeen()};
}

// A failed poll must not make the data source remember the ETag of the failed
// response: the next poll would otherwise send If-None-Match for data we never
// received, and an identical ETag on a later 200 would be discarded.
TEST(PollingDataSourceTests, FailedPollDoesNotRememberEtag) {
    auto run = RunPolling(
        {
            {500, "Internal Server Error", "\"v1\"", ""},
            {200, "OK", "\"v1\"",
             R"({"flagA": {"version":1, "value":"test"}})"},
        },
        2);

    EXPECT_EQ(1, run.init_count);
    ASSERT_GE(run.if_none_match.size(), 2u);
    EXPECT_FALSE(run.if_none_match[0]);
    EXPECT_FALSE(run.if_none_match[1]) << "If-None-Match sent after a failed poll";
}

// Mirrors the server-side fix in #665: when an accepted response has no ETag,
// the previous ETag must not be sent again. A stale ETag can produce a 304
// after the data reverts to an earlier version.
TEST(PollingDataSourceTests, ResponseWithoutEtagClearsIfNoneMatch) {
    auto run = RunPolling(
        {
            {200, "OK", "\"v1\"",
             R"({"flagA": {"version":1, "value":"test"}})"},
            {200, "OK", "", R"({"flagA": {"version":2, "value":"test"}})"},
            {200, "OK", "", R"({"flagA": {"version":2, "value":"test"}})"},
        },
        3);

    ASSERT_GE(run.if_none_match.size(), 3u);
    EXPECT_FALSE(run.if_none_match[0]);
    EXPECT_TRUE(run.if_none_match[1]);
    EXPECT_FALSE(run.if_none_match[2])
        << "stale If-None-Match sent after a response without an ETag";
}
