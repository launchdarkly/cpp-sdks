#include <gtest/gtest.h>

#include "data_sources/polling_data_source.hpp"

#include <launchdarkly/config/shared/defaults.hpp>
#include <launchdarkly/context_builder.hpp>
#include <launchdarkly/logging/null_logger.hpp>
#include <launchdarkly/network/http_requester.hpp>

#include <boost/asio/io_context.hpp>

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>

namespace launchdarkly::client_side::data_sources {

class PollingDataSourceTestPeer {
   public:
    static void HandlePollResult(PollingDataSource& source,
                                 network::HttpResult res) {
        source.HandlePollResult(std::move(res));
    }
    static std::optional<std::string> IfNoneMatch(
        PollingDataSource const& source) {
        auto const& headers = source.request_.Properties().BaseHeaders();
        auto it = headers.find("If-None-Match");
        if (it == headers.end()) {
            return std::nullopt;
        }
        return it->second;
    }
};

}  // namespace launchdarkly::client_side::data_sources

using namespace launchdarkly;
using namespace launchdarkly::client_side;
using namespace launchdarkly::client_side::data_sources;

namespace {

using ClientDefaults = config::shared::Defaults<config::shared::ClientSDK>;

class CountingSink final : public IDataSourceUpdateSink {
   public:
    void Init(
        Context const& /*context*/,
        std::unordered_map<std::string, ItemDescriptor> /*data*/) override {
        ++init_count;
    }
    void Upsert(Context const& /*context*/,
                std::string /*key*/,
                ItemDescriptor /*item*/) override {}
    void Apply(Context const& /*context*/,
               FlagChangeSet /*change_set*/,
               bool /*from_cache*/) override {}

    int init_count = 0;
};

constexpr char const* kValidBody =
    R"({"flagA": {"version":1, "value":"test"}})";

network::HttpResult Ok(std::optional<std::string> etag,
                       std::string body = kValidBody) {
    network::HttpResult::HeadersType headers;
    if (etag) {
        headers.emplace("etag", *etag);
    }
    return {200, std::move(body), std::move(headers)};
}

// Builds a polling data source that never sends a request. The tests feed
// responses to it directly.
class PollingDataSourceEtagTest : public ::testing::Test {
   protected:
    PollingDataSourceEtagTest()
        : logger_(logging::NullLogger()),
          source_(std::make_shared<PollingDataSource>(
              ClientDefaults::ServiceEndpoints(),
              config::shared::built::DataSourceConfig<
                  config::shared::ClientSDK>{ClientDefaults::PollingConfig(),
                                             /* with_reasons= */ false,
                                             /* use_report= */ false},
              ClientDefaults::HttpProperties(),
              ioc_.get_executor(),
              ContextBuilder().Kind("user", "user-key").Build(),
              sink_,
              status_manager_,
              logger_)) {}

    void Handle(network::HttpResult res) {
        PollingDataSourceTestPeer::HandlePollResult(*source_, std::move(res));
    }

    std::optional<std::string> IfNoneMatch() const {
        return PollingDataSourceTestPeer::IfNoneMatch(*source_);
    }

    int InitCount() const { return sink_.init_count; }

   private:
    boost::asio::io_context ioc_;
    Logger logger_;
    DataSourceStatusManager status_manager_;
    CountingSink sink_;
    std::shared_ptr<PollingDataSource> source_;
};

}  // namespace

TEST_F(PollingDataSourceEtagTest, SendsEtagFromAcceptedResponse) {
    Handle(Ok("etag-a"));

    EXPECT_EQ(1, InitCount());
    EXPECT_EQ(std::string{"etag-a"}, IfNoneMatch());
}

TEST_F(PollingDataSourceEtagTest, ClearsEtagWhenAcceptedResponseHasNone) {
    Handle(Ok("etag-a"));
    Handle(Ok(std::nullopt));

    EXPECT_EQ(2, InitCount());
    EXPECT_FALSE(IfNoneMatch().has_value());
}

TEST_F(PollingDataSourceEtagTest, ReplacesEtagWithNewerAcceptedEtag) {
    Handle(Ok("etag-a"));
    Handle(Ok("etag-b"));

    EXPECT_EQ(2, InitCount());
    EXPECT_EQ(std::string{"etag-b"}, IfNoneMatch());
}

TEST_F(PollingDataSourceEtagTest, KeepsEtagWhenResponseIsNotModified) {
    Handle(Ok("etag-a"));
    Handle(network::HttpResult{304, std::nullopt, {}});

    EXPECT_EQ(1, InitCount());
    EXPECT_EQ(std::string{"etag-a"}, IfNoneMatch());
}

TEST_F(PollingDataSourceEtagTest, IgnoresEtagFromErrorResponse) {
    Handle(Ok("etag-a"));
    Handle(network::HttpResult{500, std::nullopt, {{"etag", "etag-b"}}});

    EXPECT_EQ(std::string{"etag-a"}, IfNoneMatch());
}

TEST_F(PollingDataSourceEtagTest, IgnoresEtagFromUnparseableBody) {
    Handle(Ok("etag-a"));
    Handle(Ok("etag-b", "not json"));

    EXPECT_EQ(1, InitCount());
    EXPECT_EQ(std::string{"etag-a"}, IfNoneMatch());
}

TEST_F(PollingDataSourceEtagTest, IgnoresEtagFromInvalidPayload) {
    Handle(Ok("etag-a"));
    Handle(Ok("etag-b", R"({"potato": {}})"));

    EXPECT_EQ(1, InitCount());
    EXPECT_EQ(std::string{"etag-a"}, IfNoneMatch());
}

// An error response with an ETag must not cause a later 200 with the same
// ETag to be skipped.
TEST_F(PollingDataSourceEtagTest,
       AppliesPayloadWithEtagOfEarlierErrorResponse) {
    Handle(network::HttpResult{500, std::nullopt, {{"etag", "etag-a"}}});
    EXPECT_FALSE(IfNoneMatch().has_value());

    Handle(Ok("etag-a"));
    EXPECT_EQ(1, InitCount());
    EXPECT_EQ(std::string{"etag-a"}, IfNoneMatch());
}
