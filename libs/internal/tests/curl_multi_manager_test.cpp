#ifdef LD_CURL_NETWORKING

#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <future>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifndef _WIN32
#include <unistd.h>
#endif

#include <curl/curl.h>
#include <openssl/evp.h>
#include <openssl/rsa.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>

#include <launchdarkly/network/curl_multi_manager.hpp>

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
using tcp = net::ip::tcp;

using launchdarkly::network::CurlMultiManager;

namespace {

constexpr auto kWaitTime = std::chrono::seconds(10);

// What the test server does after it reads a request.
enum class ServerMode {
    // Respond, and keep the connection open for more requests.
    kKeepConnection,
    // Respond, and close the connection.
    kCloseConnection,
    // Do not respond, and keep the connection open.
    kNoResponse,
};

// HTTP server that responds "ok" to each request. AcceptedConnections and
// ReceivedRequests are thread-safe. Call Accept before the io_context runs.
class TestServer {
   public:
    TestServer(net::io_context* ioc, ServerMode mode)
        : acceptor_(*ioc, tcp::endpoint(net::ip::address_v4::loopback(), 0)),
          mode_(mode) {}

    void Accept() {
        acceptor_.async_accept([this](beast::error_code const& ec,
                                      tcp::socket socket) {
            if (ec) {
                return;
            }
            ++accepted_connections_;
            auto session = std::make_shared<Session>(this, std::move(socket));
            sessions_.push_back(session);
            session->Read();
            Accept();
        });
    }

    std::string Url() const {
        return "http://127.0.0.1:" +
               std::to_string(acceptor_.local_endpoint().port()) + "/";
    }

    int AcceptedConnections() const { return accepted_connections_; }

    int ReceivedRequests() const { return received_requests_; }

   private:
    class Session : public std::enable_shared_from_this<Session> {
       public:
        Session(TestServer* server, tcp::socket socket)
            : server_(server), socket_(std::move(socket)) {}

        void Read() {
            request_ = {};
            http::async_read(socket_, buffer_, request_,
                             [self = shared_from_this()](
                                 beast::error_code const& ec, std::size_t) {
                                 if (!ec) {
                                     self->Respond();
                                 }
                             });
        }

       private:
        void Respond() {
            ++server_->received_requests_;
            if (server_->mode_ == ServerMode::kNoResponse) {
                return;
            }
            bool const keep_connection =
                server_->mode_ == ServerMode::kKeepConnection;
            response_ = {http::status::ok, request_.version()};
            response_.body() = "ok";
            response_.keep_alive(keep_connection);
            response_.prepare_payload();
            http::async_write(socket_, response_,
                              [self = shared_from_this(), keep_connection](
                                  beast::error_code ec, std::size_t) {
                                  if (ec) {
                                      return;
                                  }
                                  if (keep_connection) {
                                      self->Read();
                                  } else {
                                      self->socket_.shutdown(
                                          tcp::socket::shutdown_send, ec);
                                  }
                              });
        }

        TestServer* server_;
        tcp::socket socket_;
        beast::flat_buffer buffer_;
        http::request<http::string_body> request_;
        http::response<http::string_body> response_;
    };

    tcp::acceptor acceptor_;
    ServerMode const mode_;
    std::atomic<int> accepted_connections_{0};
    std::atomic<int> received_requests_{0};
    std::vector<std::shared_ptr<Session>> sessions_;
};

// Gives the context a new self-signed certificate and its private key.
void UseTestCertificate(net::ssl::context* context) {
    std::unique_ptr<EVP_PKEY_CTX, decltype(&EVP_PKEY_CTX_free)> key_context(
        EVP_PKEY_CTX_new_id(EVP_PKEY_RSA, nullptr), EVP_PKEY_CTX_free);
    ASSERT_TRUE(key_context);
    ASSERT_EQ(1, EVP_PKEY_keygen_init(key_context.get()));
    ASSERT_EQ(1, EVP_PKEY_CTX_set_rsa_keygen_bits(key_context.get(), 2048));
    EVP_PKEY* raw_key = nullptr;
    ASSERT_EQ(1, EVP_PKEY_keygen(key_context.get(), &raw_key));
    std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)> key(raw_key,
                                                            EVP_PKEY_free);

    std::unique_ptr<X509, decltype(&X509_free)> certificate(X509_new(),
                                                            X509_free);
    ASSERT_TRUE(certificate);
    ASSERT_EQ(1, X509_set_version(certificate.get(), 2));
    ASSERT_EQ(1, ASN1_INTEGER_set(X509_get_serialNumber(certificate.get()), 1));
    ASSERT_TRUE(X509_gmtime_adj(X509_getm_notBefore(certificate.get()), 0));
    ASSERT_TRUE(X509_gmtime_adj(X509_getm_notAfter(certificate.get()), 3600));
    ASSERT_EQ(1, X509_set_pubkey(certificate.get(), key.get()));
    std::unique_ptr<X509_NAME, decltype(&X509_NAME_free)> name(X509_NAME_new(),
                                                               X509_NAME_free);
    ASSERT_TRUE(name);
    ASSERT_EQ(
        1, X509_NAME_add_entry_by_txt(
               name.get(), "CN", MBSTRING_ASC,
               reinterpret_cast<unsigned char const*>("localhost"), -1, -1, 0));
    ASSERT_EQ(1, X509_set_subject_name(certificate.get(), name.get()));
    ASSERT_EQ(1, X509_set_issuer_name(certificate.get(), name.get()));
    ASSERT_NE(0, X509_sign(certificate.get(), key.get(), EVP_sha256()));

    ASSERT_EQ(1, SSL_CTX_use_certificate(context->native_handle(),
                                         certificate.get()));
    ASSERT_EQ(1, SSL_CTX_use_PrivateKey(context->native_handle(), key.get()));
}

// HTTPS server that responds "ok" to the first request on each connection, and
// asks the client to close the connection. The server keeps the connection
// open, and does not reply to the TLS shutdown of the client. Not thread-safe.
// Call Start before the io_context runs.
class TlsTestServer {
   public:
    explicit TlsTestServer(net::io_context* ioc)
        : acceptor_(*ioc, tcp::endpoint(net::ip::address_v4::loopback(), 0)),
          context_(net::ssl::context::tls_server) {}

    void Start() {
        UseTestCertificate(&context_);
        Accept();
    }

    std::string Url() const {
        return "https://127.0.0.1:" +
               std::to_string(acceptor_.local_endpoint().port()) + "/";
    }

   private:
    class Session : public std::enable_shared_from_this<Session> {
       public:
        Session(tcp::socket socket, net::ssl::context* context)
            : stream_(std::move(socket), *context) {}

        void Run() {
            stream_.async_handshake(
                net::ssl::stream_base::server,
                [self = shared_from_this()](beast::error_code const& ec) {
                    if (!ec) {
                        self->Read();
                    }
                });
        }

       private:
        void Read() {
            http::async_read(stream_, buffer_, request_,
                             [self = shared_from_this()](
                                 beast::error_code const& ec, std::size_t) {
                                 if (!ec) {
                                     self->Respond();
                                 }
                             });
        }

        void Respond() {
            response_ = {http::status::ok, request_.version()};
            response_.body() = "ok";
            response_.keep_alive(false);
            response_.prepare_payload();
            http::async_write(stream_, response_,
                              [self = shared_from_this()](
                                  beast::error_code const&, std::size_t) {});
        }

        net::ssl::stream<tcp::socket> stream_;
        beast::flat_buffer buffer_;
        http::request<http::string_body> request_;
        http::response<http::string_body> response_;
    };

    void Accept() {
        acceptor_.async_accept(
            [this](beast::error_code const& ec, tcp::socket socket) {
                if (ec) {
                    return;
                }
                auto session =
                    std::make_shared<Session>(std::move(socket), &context_);
                sessions_.push_back(session);
                session->Run();
                Accept();
            });
    }

    tcp::acceptor acceptor_;
    net::ssl::context context_;
    std::vector<std::shared_ptr<Session>> sessions_;
};

// Records the result of each socket close that CURL does. Thread-safe.
class CloseRecorder {
   public:
    static int Close(void* clientp, curl_socket_t item) {
#ifdef _WIN32
        int const result = closesocket(item);
#else
        int const result = close(item);
#endif
        auto* recorder = static_cast<CloseRecorder*>(clientp);
        std::lock_guard lock(recorder->mutex_);
        recorder->results_.push_back(result);
        return result;
    }

    std::vector<int> Results() const {
        std::lock_guard lock(mutex_);
        return results_;
    }

   private:
    mutable std::mutex mutex_;
    std::vector<int> results_;
};

struct Response {
    CURLcode code;
    std::string body;
};

size_t AppendBody(char* data, size_t size, size_t count, void* userp) {
    static_cast<std::string*>(userp)->append(data, size * count);
    return size * count;
}

class CurlMultiManagerTest : public ::testing::Test {
   protected:
    void TearDown() override {
        RunOnIoThread([this] {
            manager_.reset();
            easy_.reset();
        });
        ioc_.stop();
        if (thread_.joinable()) {
            thread_.join();
        }
    }

    void Start(ServerMode mode) {
        server_ = std::make_unique<TestServer>(&ioc_, mode);
        server_->Accept();
        url_ = server_->Url();
        StartManager();
    }

    void StartTls() {
        tls_server_ = std::make_unique<TlsTestServer>(&ioc_);
        tls_server_->Start();
        url_ = tls_server_->Url();
        StartManager();
    }

    void StartManager() {
        manager_ = CurlMultiManager::create(ioc_.get_executor());
        thread_ = std::thread([this] { ioc_.run(); });
    }

    // Runs a GET request on the manager. If close_recorder is not null, it
    // records the closes of the sockets of the request. The handle of the
    // request goes in easy_.
    std::future<Response> StartGet(CloseRecorder* close_recorder = nullptr) {
        auto promise = std::make_shared<std::promise<Response>>();
        auto future = promise->get_future();
        net::post(ioc_, [this, promise, close_recorder] {
            std::shared_ptr<CURL> easy(curl_easy_init(), curl_easy_cleanup);
            easy_ = easy;
            auto body = std::make_shared<std::string>();
            curl_easy_setopt(easy.get(), CURLOPT_URL, url_.c_str());
            // The TLS test server uses a self-signed certificate.
            curl_easy_setopt(easy.get(), CURLOPT_SSL_VERIFYPEER, 0L);
            curl_easy_setopt(easy.get(), CURLOPT_SSL_VERIFYHOST, 0L);
            curl_easy_setopt(easy.get(), CURLOPT_WRITEFUNCTION, AppendBody);
            curl_easy_setopt(easy.get(), CURLOPT_WRITEDATA, body.get());
            if (close_recorder) {
                curl_easy_setopt(easy.get(), CURLOPT_CLOSESOCKETFUNCTION,
                                 CloseRecorder::Close);
                curl_easy_setopt(easy.get(), CURLOPT_CLOSESOCKETDATA,
                                 close_recorder);
            }
            manager_->add_handle(
                easy, /* headers= */ nullptr,
                [promise, body](std::shared_ptr<CURL>,
                                CurlMultiManager::Result result) {
                    promise->set_value(Response{result.curl_code, *body});
                });
        });
        return future;
    }

    Response Get(CloseRecorder* close_recorder = nullptr) {
        auto future = StartGet(close_recorder);
        if (future.wait_for(kWaitTime) != std::future_status::ready) {
            ADD_FAILURE() << "The request did not complete";
            return Response{CURLE_OPERATION_TIMEDOUT, ""};
        }
        return future.get();
    }

    template <typename Function>
    void RunOnIoThread(Function function) {
        auto done = std::make_shared<std::promise<void>>();
        auto future = done->get_future();
        net::post(ioc_, [function = std::move(function), done] {
            function();
            done->set_value();
        });
        ASSERT_EQ(std::future_status::ready, future.wait_for(kWaitTime));
    }

    template <typename Predicate>
    bool WaitFor(Predicate predicate) {
        auto const deadline = std::chrono::steady_clock::now() + kWaitTime;
        while (!predicate()) {
            if (std::chrono::steady_clock::now() > deadline) {
                return false;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        return true;
    }

    // Members are destroyed in reverse order. The server and the manager use
    // the io_context, so the io_context is first.
    net::io_context ioc_;
    std::unique_ptr<TestServer> server_;
    std::unique_ptr<TlsTestServer> tls_server_;
    std::string url_;
    // The handle of the last request. Use it only on the IO thread.
    std::shared_ptr<CURL> easy_;
    std::shared_ptr<CurlMultiManager> manager_;
    std::thread thread_;
};

}  // namespace

TEST_F(CurlMultiManagerTest, ReusesConnectionForLaterRequest) {
    Start(ServerMode::kKeepConnection);

    for (int i = 0; i < 3; ++i) {
        auto const response = Get();
        EXPECT_EQ(CURLE_OK, response.code) << curl_easy_strerror(response.code);
        EXPECT_EQ("ok", response.body);
    }

    EXPECT_EQ(1, server_->AcceptedConnections());
}

TEST_F(CurlMultiManagerTest, LaterRequestsGetResponsesOnNewConnections) {
    Start(ServerMode::kCloseConnection);

    for (int i = 0; i < 5; ++i) {
        auto const response = Get();
        EXPECT_EQ(CURLE_OK, response.code) << curl_easy_strerror(response.code);
        EXPECT_EQ("ok", response.body);
    }

    EXPECT_EQ(5, server_->AcceptedConnections());
}

TEST_F(CurlMultiManagerTest, ClosesIdleConnectionWhenDestroyed) {
    Start(ServerMode::kKeepConnection);
    CloseRecorder close_recorder;

    auto const response = Get(&close_recorder);
    EXPECT_EQ(CURLE_OK, response.code) << curl_easy_strerror(response.code);

    RunOnIoThread([this] { manager_.reset(); });

    EXPECT_EQ(std::vector<int>{0}, close_recorder.Results());
}

TEST_F(CurlMultiManagerTest, ClosesActiveConnectionWhenDestroyed) {
    Start(ServerMode::kNoResponse);
    CloseRecorder close_recorder;

    StartGet(&close_recorder);
    ASSERT_TRUE(WaitFor([this] { return server_->ReceivedRequests() == 1; }));

    RunOnIoThread([this] { manager_.reset(); });

    EXPECT_EQ(std::vector<int>{0}, close_recorder.Results());
}

TEST_F(CurlMultiManagerTest, ClosesConnectionInTlsShutdownWhenDestroyed) {
    StartTls();
    CloseRecorder close_recorder;

    auto const response = Get(&close_recorder);
    EXPECT_EQ(CURLE_OK, response.code) << curl_easy_strerror(response.code);
    EXPECT_EQ("ok", response.body);

    RunOnIoThread([this] { manager_.reset(); });

    EXPECT_EQ(std::vector<int>{0}, close_recorder.Results());
}

TEST_F(CurlMultiManagerTest, RemoveHandleClosesActiveConnection) {
    Start(ServerMode::kNoResponse);
    CloseRecorder close_recorder;

    auto response = StartGet(&close_recorder);
    ASSERT_TRUE(WaitFor([this] { return server_->ReceivedRequests() == 1; }));

    RunOnIoThread([this] { manager_->remove_handle(easy_); });

    EXPECT_EQ(std::vector<int>{0}, close_recorder.Results());

    // The manager destroys the callback without a call, so the promise of the
    // request breaks.
    RunOnIoThread([] {});
    ASSERT_EQ(std::future_status::ready,
              response.wait_for(std::chrono::seconds(0)));
    EXPECT_THROW(response.get(), std::future_error);
}

TEST_F(CurlMultiManagerTest, RemoveHandleIgnoresCompletedTransfer) {
    Start(ServerMode::kKeepConnection);
    CloseRecorder close_recorder;

    auto const response = Get(&close_recorder);
    EXPECT_EQ(CURLE_OK, response.code) << curl_easy_strerror(response.code);

    RunOnIoThread([this] { manager_->remove_handle(easy_); });

    // CURL keeps the idle connection, and a later request uses it.
    EXPECT_TRUE(close_recorder.Results().empty());
    EXPECT_EQ(CURLE_OK, Get().code);
    EXPECT_EQ(1, server_->AcceptedConnections());

    RunOnIoThread([this] { manager_.reset(); });

    EXPECT_EQ(std::vector<int>{0}, close_recorder.Results());
}

#endif  // LD_CURL_NETWORKING
