#include <gtest/gtest.h>

#include <data_components/status_notifications/data_source_status_manager.hpp>
#include <data_interfaces/source/ifdv2_initializer.hpp>
#include <data_interfaces/source/ifdv2_initializer_factory.hpp>
#include <data_interfaces/source/ifdv2_synchronizer.hpp>
#include <data_interfaces/source/ifdv2_synchronizer_factory.hpp>
#include <data_systems/fdv2/fdv2_data_system.hpp>

#include <launchdarkly/async/promise.hpp>
#include <launchdarkly/data_model/flag.hpp>
#include <launchdarkly/data_model/segment.hpp>
#include <launchdarkly/logging/logger.hpp>
#include <launchdarkly/server_side/data_source_status.hpp>

#include <boost/asio/io_context.hpp>

#include <chrono>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using namespace launchdarkly;
using namespace launchdarkly::server_side;
using namespace launchdarkly::server_side::data_interfaces;
using namespace launchdarkly::server_side::data_systems;
using namespace std::chrono_literals;

namespace {

Logger MakeNullLogger() {
    struct NullBackend : ILogBackend {
        bool Enabled(LogLevel) noexcept override { return false; }
        void Write(LogLevel, std::string) noexcept override {}
    };
    return Logger{std::make_shared<NullBackend>()};
}

// Initializer that resolves Run() with a single pre-set result.
class MockInitializer : public IFDv2Initializer {
   public:
    MockInitializer(FDv2SourceResult result, bool* closed_flag = nullptr)
        : result_(std::move(result)), closed_flag_(closed_flag) {}

    async::Future<FDv2SourceResult> Run() override {
        return async::MakeFuture(std::move(result_));
    }

    void Close() override {
        if (closed_flag_) {
            *closed_flag_ = true;
        }
    }

    std::string const& Identity() const override {
        static std::string const id = "mock initializer";
        return id;
    }

   private:
    FDv2SourceResult result_;
    bool* closed_flag_;
};

// Synchronizer that resolves successive Next() calls from a queue of results.
// Once the queue is exhausted, returns Shutdown to terminate orchestration —
// unless `stall_after_results` is set, in which case the next Future never
// resolves (useful for tests where a condition's timer must win the race).
class MockSynchronizer : public IFDv2Synchronizer {
   public:
    MockSynchronizer(std::vector<FDv2SourceResult> results,
                     bool* closed_flag = nullptr,
                     std::vector<data_model::Selector>* next_calls = nullptr,
                     bool stall_after_results = false)
        : results_(std::move(results)),
          closed_flag_(closed_flag),
          next_calls_(next_calls),
          stall_after_results_(stall_after_results) {}

    async::Future<FDv2SourceResult> Next(
        data_model::Selector selector) override {
        if (next_calls_) {
            next_calls_->push_back(selector);
        }
        if (call_index_ < results_.size()) {
            return async::MakeFuture(std::move(results_[call_index_++]));
        }
        if (stall_after_results_) {
            return stall_promise_.GetFuture();
        }
        return async::MakeFuture(
            FDv2SourceResult{FDv2SourceResult::Shutdown{}});
    }

    void Close() override {
        stall_promise_.Resolve(FDv2SourceResult{FDv2SourceResult::Shutdown{}});
        if (closed_flag_) {
            *closed_flag_ = true;
        }
    }

    std::string const& Identity() const override {
        static std::string const id = "mock synchronizer";
        return id;
    }

   private:
    std::vector<FDv2SourceResult> results_;
    std::size_t call_index_ = 0;
    bool* closed_flag_;
    std::vector<data_model::Selector>* next_calls_;
    bool stall_after_results_;
    async::Promise<FDv2SourceResult> stall_promise_;
};

// One-shot factory: returns a pre-supplied source on its first Build() call.
// Tracks build_count_ so tests can assert whether the factory was invoked.
class OneShotInitializerFactory : public IFDv2InitializerFactory {
   public:
    explicit OneShotInitializerFactory(std::unique_ptr<IFDv2Initializer> source)
        : source_(std::move(source)) {}

    std::unique_ptr<IFDv2Initializer> Build() override {
        ++build_count_;
        return std::move(source_);
    }

    int build_count_ = 0;
    std::unique_ptr<IFDv2Initializer> source_;
};

class OneShotSynchronizerFactory : public IFDv2SynchronizerFactory {
   public:
    explicit OneShotSynchronizerFactory(
        std::unique_ptr<IFDv2Synchronizer> source)
        : source_(std::move(source)) {}

    std::unique_ptr<IFDv2Synchronizer> Build() override {
        ++build_count_;
        return std::move(source_);
    }

    int build_count_ = 0;
    std::unique_ptr<IFDv2Synchronizer> source_;
};

class FDv1FallbackOneShotFactory : public OneShotSynchronizerFactory {
   public:
    explicit FDv1FallbackOneShotFactory(
        std::unique_ptr<IFDv2Synchronizer> source)
        : OneShotSynchronizerFactory(std::move(source)) {}

    bool IsFDv1Fallback() const override { return true; }
};

// Returns each pre-supplied source in order on successive Build() calls.
// Returns nullptr once the supply is exhausted. Used in tests that exercise
// wrap-around or recovery, where the same factory is built more than once.
class MultiShotSynchronizerFactory : public IFDv2SynchronizerFactory {
   public:
    explicit MultiShotSynchronizerFactory(
        std::vector<std::unique_ptr<IFDv2Synchronizer>> sources)
        : sources_(std::move(sources)) {}

    std::unique_ptr<IFDv2Synchronizer> Build() override {
        ++build_count_;
        if (build_count_ <= static_cast<int>(sources_.size())) {
            return std::move(sources_[build_count_ - 1]);
        }
        return nullptr;
    }

    int build_count_ = 0;

   private:
    std::vector<std::unique_ptr<IFDv2Synchronizer>> sources_;
};

// Initializer whose Run() returns an unresolved Future. Used to exercise
// destruction with orchestration in flight.
class StalledInitializer : public IFDv2Initializer {
   public:
    explicit StalledInitializer(bool* closed_flag)
        : closed_flag_(closed_flag) {}

    async::Future<FDv2SourceResult> Run() override {
        return promise_.GetFuture();
    }

    void Close() override {
        if (closed_flag_) {
            *closed_flag_ = true;
        }
    }

    std::string const& Identity() const override {
        static std::string const id = "stalled initializer";
        return id;
    }

   private:
    async::Promise<FDv2SourceResult> promise_;
    bool* closed_flag_;
};

// Synchronizer whose Next() returns an unresolved Future. Used to exercise
// destruction with orchestration in flight.
class StalledSynchronizer : public IFDv2Synchronizer {
   public:
    explicit StalledSynchronizer(bool* closed_flag)
        : closed_flag_(closed_flag) {}

    async::Future<FDv2SourceResult> Next(data_model::Selector) override {
        return promise_.GetFuture();
    }

    void Close() override {
        promise_.Resolve(FDv2SourceResult{FDv2SourceResult::Shutdown{}});
        if (closed_flag_) {
            *closed_flag_ = true;
        }
    }

    std::string const& Identity() const override {
        static std::string const id = "stalled synchronizer";
        return id;
    }

   private:
    async::Promise<FDv2SourceResult> promise_;
    bool* closed_flag_;
};

data_model::Selector MakeSelector(std::int64_t version, std::string state) {
    return data_model::Selector{
        data_model::Selector::State{version, std::move(state)}};
}

FDv2SourceResult MakeFullChangeSetResult(std::vector<ItemChange> items,
                                         data_model::Selector selector) {
    return FDv2SourceResult{FDv2SourceResult::ChangeSet{
        data_model::ChangeSet<ChangeSetData>{
            data_model::ChangeSetType::kFull,
            std::move(items),
            std::move(selector),
        },
    }};
}

}  // namespace

// ============================================================================
// Lifecycle
// ============================================================================

TEST(FDv2DataSystemTest, OfflineMode_NoFactories_StatusValid) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    FDv2DataSystem ds({}, {}, /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    // Initialize with no sources; orchestration should not be posted.
    ds.Initialize();

    // Offline mode: status reaches Valid synchronously, store stays empty.
    EXPECT_EQ(status_manager.Status().State(),
              DataSourceStatus::DataSourceState::kValid);
    EXPECT_FALSE(ds.Initialized());
}

// ============================================================================
// Initializer phase
// ============================================================================

TEST(FDv2DataSystemTest, InitializerWithBasis_AppliesAndStatusValid) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    data_model::Flag flag_a;
    flag_a.key = "flagA";
    flag_a.version = 1;

    auto initializer =
        std::make_unique<MockInitializer>(MakeFullChangeSetResult(
            ChangeSetData{
                ItemChange{"flagA", data_model::FlagDescriptor(flag_a)},
            },
            MakeSelector(1, "state-1")));

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(
        std::make_unique<OneShotInitializerFactory>(std::move(initializer)));

    FDv2DataSystem ds(std::move(initializers), {},
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    // Run the initializer to completion.
    ds.Initialize();
    ioc.run();

    // The Full changeset's flag is now visible and status is Valid.
    EXPECT_EQ(status_manager.Status().State(),
              DataSourceStatus::DataSourceState::kValid);
    EXPECT_TRUE(ds.Initialized());
    auto fetched = ds.GetFlag("flagA");
    ASSERT_TRUE(fetched);
    EXPECT_EQ(1u, fetched->version);
}

TEST(FDv2DataSystemTest, InitializerInterrupted_AdvancesToNextInitializer) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    data_model::Flag flag_a;
    flag_a.key = "flagA";
    flag_a.version = 1;

    auto first = std::make_unique<MockInitializer>(
        FDv2SourceResult{FDv2SourceResult::Interrupted{
            FDv2SourceResult::ErrorInfo{
                FDv2SourceResult::ErrorInfo::ErrorKind::kNetworkError, 0,
                "boom", std::chrono::system_clock::now()},
        }});
    auto first_factory =
        std::make_unique<OneShotInitializerFactory>(std::move(first));
    auto* first_factory_ptr = first_factory.get();

    auto second = std::make_unique<MockInitializer>(MakeFullChangeSetResult(
        ChangeSetData{
            ItemChange{"flagA", data_model::FlagDescriptor(flag_a)},
        },
        MakeSelector(1, "state-1")));
    auto second_factory =
        std::make_unique<OneShotInitializerFactory>(std::move(second));
    auto* second_factory_ptr = second_factory.get();

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(std::move(first_factory));
    initializers.push_back(std::move(second_factory));

    FDv2DataSystem ds(std::move(initializers), {},
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    // Run; first initializer fails, orchestrator should fall through to
    // the second.
    ds.Initialize();
    ioc.run();

    // Both factories were used; data from the second is in the store.
    EXPECT_EQ(1, first_factory_ptr->build_count_);
    EXPECT_EQ(1, second_factory_ptr->build_count_);
    EXPECT_TRUE(ds.Initialized());
    EXPECT_TRUE(ds.GetFlag("flagA"));
    EXPECT_EQ(status_manager.Status().State(),
              DataSourceStatus::DataSourceState::kValid);
}

TEST(FDv2DataSystemTest,
     InitializerChangeSet_WithoutSelector_ContinuesToNextInitializer) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    data_model::Flag flag_a;
    flag_a.key = "flagA";
    flag_a.version = 1;

    data_model::Flag flag_b;
    flag_b.key = "flagB";
    flag_b.version = 1;

    // First initializer applies a Full changeset but with an EMPTY selector
    // (no basis). Orchestrator should still try the next initializer.
    auto first = std::make_unique<MockInitializer>(MakeFullChangeSetResult(
        ChangeSetData{
            ItemChange{"flagA", data_model::FlagDescriptor(flag_a)},
        },
        data_model::Selector{}));
    auto first_factory =
        std::make_unique<OneShotInitializerFactory>(std::move(first));
    auto* first_factory_ptr = first_factory.get();

    // Second initializer applies a Partial changeset (does not clear the
    // store) with a non-empty selector that ends the initializer phase.
    auto second = std::make_unique<MockInitializer>(
        FDv2SourceResult{FDv2SourceResult::ChangeSet{
            data_model::ChangeSet<ChangeSetData>{
                data_model::ChangeSetType::kPartial,
                ChangeSetData{
                    ItemChange{"flagB", data_model::FlagDescriptor(flag_b)},
                },
                MakeSelector(1, "state-1"),
            },
        }});
    auto second_factory =
        std::make_unique<OneShotInitializerFactory>(std::move(second));
    auto* second_factory_ptr = second_factory.get();

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(std::move(first_factory));
    initializers.push_back(std::move(second_factory));

    FDv2DataSystem ds(std::move(initializers), {},
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // Both initializers ran. Both flags are present: flagA was applied by the
    // first initializer (Full, no selector); flagB was applied by the second
    // (Partial, with selector) which doesn't clear the store.
    EXPECT_EQ(1, first_factory_ptr->build_count_);
    EXPECT_EQ(1, second_factory_ptr->build_count_);
    EXPECT_TRUE(ds.GetFlag("flagA"));
    EXPECT_TRUE(ds.GetFlag("flagB"));
}

TEST(FDv2DataSystemTest,
     InitializerWithBasis_StopsBeforeRemainingInitializers) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    auto first = std::make_unique<MockInitializer>(
        MakeFullChangeSetResult(ChangeSetData{}, MakeSelector(1, "state-1")));
    auto first_factory =
        std::make_unique<OneShotInitializerFactory>(std::move(first));
    auto* first_factory_ptr = first_factory.get();

    // Second initializer should never be built.
    auto second = std::make_unique<MockInitializer>(
        FDv2SourceResult{FDv2SourceResult::Shutdown{}});
    auto second_factory =
        std::make_unique<OneShotInitializerFactory>(std::move(second));
    auto* second_factory_ptr = second_factory.get();

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(std::move(first_factory));
    initializers.push_back(std::move(second_factory));

    FDv2DataSystem ds(std::move(initializers), {},
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // First was built; second was skipped because the basis was already
    // received.
    EXPECT_EQ(1, first_factory_ptr->build_count_);
    EXPECT_EQ(0, second_factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest, InitializerOnly_AllFail_TransitionsToOff) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    auto init = std::make_unique<MockInitializer>(
        FDv2SourceResult{FDv2SourceResult::Interrupted{
            FDv2SourceResult::ErrorInfo{
                FDv2SourceResult::ErrorInfo::ErrorKind::kNetworkError, 0,
                "fail", std::chrono::system_clock::now()},
        }});

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(
        std::make_unique<OneShotInitializerFactory>(std::move(init)));

    FDv2DataSystem ds(std::move(initializers), {},
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    // Run: initializer fails and there are no synchronizers to fall through to.
    ds.Initialize();
    ioc.run();

    // No data was ever applied; status transitions to Off.
    EXPECT_EQ(status_manager.Status().State(),
              DataSourceStatus::DataSourceState::kOff);
    EXPECT_FALSE(ds.Initialized());
}

// ============================================================================
// Synchronizer phase
// ============================================================================

TEST(FDv2DataSystemTest, SynchronizerChangeSet_AppliesAndStatusValid) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    data_model::Flag flag_a;
    flag_a.key = "flagA";
    flag_a.version = 7;

    std::vector<FDv2SourceResult> results;
    results.push_back(MakeFullChangeSetResult(
        ChangeSetData{
            ItemChange{"flagA", data_model::FlagDescriptor(flag_a)},
        },
        MakeSelector(7, "v7")));
    auto sync = std::make_unique<MockSynchronizer>(std::move(results));

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(
        std::make_unique<OneShotSynchronizerFactory>(std::move(sync)));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    // No initializers; orchestrator should hand directly to the synchronizer.
    ds.Initialize();
    ioc.run();

    EXPECT_EQ(status_manager.Status().State(),
              DataSourceStatus::DataSourceState::kValid);
    EXPECT_TRUE(ds.Initialized());
    auto fetched = ds.GetFlag("flagA");
    ASSERT_TRUE(fetched);
    EXPECT_EQ(7u, fetched->version);
}

TEST(FDv2DataSystemTest, SynchronizerGoodbye_StaysOnSameSynchronizer) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Synchronizer first emits Goodbye, then exhausts (returns Shutdown).
    // The synchronizer is expected to handle the goodbye internally
    // (reconnecting); the orchestrator must NOT rotate.
    auto first =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{
            FDv2SourceResult{FDv2SourceResult::Goodbye{std::nullopt}}});
    auto first_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(first));
    auto* first_factory_ptr = first_factory.get();

    // Second factory should never be built; presence detects rotation.
    auto second =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});
    auto second_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(second));
    auto* second_factory_ptr = second_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(first_factory));
    synchronizers.push_back(std::move(second_factory));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // Goodbye does not advance the factory cursor.
    EXPECT_EQ(1, first_factory_ptr->build_count_);
    EXPECT_EQ(0, second_factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest, SynchronizerInterrupted_RetriesSameSynchronizer) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Single synchronizer: first Next returns Interrupted, then (after the
    // orchestrator loops) a ChangeSet, then exhausts to Shutdown. There is
    // no second factory, so a rotation would be observable as "no second
    // build". Tests that Interrupted does NOT rotate.
    std::vector<FDv2SourceResult> results;
    results.push_back(FDv2SourceResult{FDv2SourceResult::Interrupted{
        FDv2SourceResult::ErrorInfo{
            FDv2SourceResult::ErrorInfo::ErrorKind::kNetworkError, 0,
            "transient", std::chrono::system_clock::now()},
    }});
    results.push_back(
        MakeFullChangeSetResult(ChangeSetData{}, MakeSelector(1, "state-1")));
    auto sync = std::make_unique<MockSynchronizer>(std::move(results));

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    auto factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(sync));
    auto* factory_ptr = factory.get();
    synchronizers.push_back(std::move(factory));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // Factory was built only once; the subsequent ChangeSet recovered the
    // status to Valid.
    EXPECT_EQ(1, factory_ptr->build_count_);
    EXPECT_EQ(status_manager.Status().State(),
              DataSourceStatus::DataSourceState::kValid);
}

TEST(FDv2DataSystemTest, SelectorlessFullClearsHeldSelectorAndNonePreservesIt) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;
    std::vector<FDv2SourceResult> results;
    results.push_back(
        MakeFullChangeSetResult(ChangeSetData{}, MakeSelector(1, "initial")));
    results.push_back(FDv2SourceResult{
        FDv2SourceResult::ChangeSet{data_model::ChangeSet<ChangeSetData>{
            data_model::ChangeSetType::kNone, {}, data_model::Selector{}}}});
    results.push_back(
        MakeFullChangeSetResult(ChangeSetData{}, data_model::Selector{}));
    std::vector<data_model::Selector> next_calls;
    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::make_unique<OneShotSynchronizerFactory>(
        std::make_unique<MockSynchronizer>(
            std::move(results), /* closed_flag= */ nullptr, &next_calls)));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /* fallback_condition_factory= */ nullptr,
                      /* recovery_condition_factory= */ nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    EXPECT_TRUE(ds.Initialized());
    ASSERT_EQ(4u, next_calls.size());
    EXPECT_FALSE(next_calls[0].value.has_value());
    ASSERT_TRUE(next_calls[1].value.has_value());
    EXPECT_EQ("initial", next_calls[1].value->state);
    ASSERT_TRUE(next_calls[2].value.has_value());
    EXPECT_EQ("initial", next_calls[2].value->state);
    EXPECT_FALSE(next_calls[3].value.has_value());
}

TEST(FDv2DataSystemTest, SynchronizerNext_ReceivesUpdatedSelector) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Initializer provides a basis with selector v1/state-1.
    auto initializer = std::make_unique<MockInitializer>(
        MakeFullChangeSetResult(ChangeSetData{}, MakeSelector(1, "state-1")));

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(
        std::make_unique<OneShotInitializerFactory>(std::move(initializer)));

    // Synchronizer first returns a partial changeset with a NEW selector,
    // then exhausts (Shutdown) on the next call.
    std::vector<data_model::Selector> next_calls;
    std::vector<FDv2SourceResult> results;
    results.push_back(FDv2SourceResult{FDv2SourceResult::ChangeSet{
        data_model::ChangeSet<ChangeSetData>{
            data_model::ChangeSetType::kPartial,
            ChangeSetData{},
            MakeSelector(2, "state-2"),
        },
    }});
    auto sync = std::make_unique<MockSynchronizer>(
        std::move(results), /*closed_flag=*/nullptr, &next_calls);

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(
        std::make_unique<OneShotSynchronizerFactory>(std::move(sync)));

    FDv2DataSystem ds(std::move(initializers), std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // Two Next calls: first with the initializer's selector, second with the
    // selector updated by the partial changeset.
    ASSERT_EQ(2u, next_calls.size());
    ASSERT_TRUE(next_calls[0].value.has_value());
    EXPECT_EQ(1, next_calls[0].value->version);
    EXPECT_EQ("state-1", next_calls[0].value->state);
    ASSERT_TRUE(next_calls[1].value.has_value());
    EXPECT_EQ(2, next_calls[1].value->version);
    EXPECT_EQ("state-2", next_calls[1].value->state);
}

TEST(FDv2DataSystemTest, SynchronizerGoodbye_PreservesSelectorOnNextCall) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Initializer provides a basis with selector v1/state-1.
    auto initializer = std::make_unique<MockInitializer>(
        MakeFullChangeSetResult(ChangeSetData{}, MakeSelector(1, "state-1")));

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(
        std::make_unique<OneShotInitializerFactory>(std::move(initializer)));

    // Synchronizer returns a partial changeset (selector advances to v2),
    // then a Goodbye, then exhausts via Shutdown. The orchestrator must
    // call Next a third time with the v2 selector — Goodbye is a transient
    // event the synchronizer handles internally (reconnects), and the
    // orchestrator must not regress the selector across it. Without this
    // preservation, the SDK would reconnect with stale or empty payload
    // state on every Goodbye, forcing the server into expensive xfer-full
    // responses instead of efficient xfer-changes.
    std::vector<data_model::Selector> next_calls;
    std::vector<FDv2SourceResult> results;
    results.push_back(FDv2SourceResult{FDv2SourceResult::ChangeSet{
        data_model::ChangeSet<ChangeSetData>{
            data_model::ChangeSetType::kPartial,
            ChangeSetData{},
            MakeSelector(2, "state-2"),
        },
    }});
    results.push_back(
        FDv2SourceResult{FDv2SourceResult::Goodbye{std::nullopt}});
    auto sync = std::make_unique<MockSynchronizer>(
        std::move(results), /*closed_flag=*/nullptr, &next_calls);

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(
        std::make_unique<OneShotSynchronizerFactory>(std::move(sync)));

    FDv2DataSystem ds(std::move(initializers), std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // Three Next calls: first with v1 from the initializer, second with v2
    // after the partial changeset, third with v2 still — Goodbye does not
    // regress the selector.
    ASSERT_EQ(3u, next_calls.size());

    ASSERT_TRUE(next_calls[0].value.has_value());
    EXPECT_EQ(1, next_calls[0].value->version);
    EXPECT_EQ("state-1", next_calls[0].value->state);

    ASSERT_TRUE(next_calls[1].value.has_value());
    EXPECT_EQ(2, next_calls[1].value->version);
    EXPECT_EQ("state-2", next_calls[1].value->state);

    ASSERT_TRUE(next_calls[2].value.has_value());
    EXPECT_EQ(2, next_calls[2].value->version);
    EXPECT_EQ("state-2", next_calls[2].value->state);
}

TEST(FDv2DataSystemTest,
     SynchronizerTerminalError_StatusInterruptedAndAdvance) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // First synchronizer applies a changeset (-> Valid), then fails terminally.
    std::vector<FDv2SourceResult> first_results;
    first_results.push_back(
        MakeFullChangeSetResult(ChangeSetData{}, MakeSelector(1, "state-1")));
    first_results.push_back(FDv2SourceResult{FDv2SourceResult::TerminalError{
        FDv2SourceResult::ErrorInfo{
            FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse, 401,
            "unauthorized", std::chrono::system_clock::now()},
    }});
    auto first = std::make_unique<MockSynchronizer>(std::move(first_results));
    auto first_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(first));
    auto* first_factory_ptr = first_factory.get();

    auto second = std::make_unique<MockSynchronizer>(
        std::vector<FDv2SourceResult>{});  // empty -> Shutdown
    auto second_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(second));
    auto* second_factory_ptr = second_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(first_factory));
    synchronizers.push_back(std::move(second_factory));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // First synchronizer set status to Valid, then the terminal error pushed
    // it to Interrupted; after rotating to the second synchronizer (which
    // immediately exits via Shutdown), Interrupted is the final non-Off
    // state seen.
    EXPECT_EQ(1, first_factory_ptr->build_count_);
    EXPECT_EQ(1, second_factory_ptr->build_count_);
    EXPECT_EQ(status_manager.Status().State(),
              DataSourceStatus::DataSourceState::kInterrupted);
}

TEST(FDv2DataSystemTest, SynchronizerCycledExhaustion_TransitionsToOff) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Single synchronizer that fails terminally on its first Next. The
    // orchestrator advances past the only factory and finds no more,
    // exhausting sources.
    auto sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{
            FDv2SourceResult{FDv2SourceResult::TerminalError{
                FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse, 401,
                    "unauthorized", std::chrono::system_clock::now()},
            }}});

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(
        std::make_unique<OneShotSynchronizerFactory>(std::move(sync)));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    // Synchronizer fails terminally; no more factories to try.
    ds.Initialize();
    ioc.run();

    // We cycled through all synchronizers; status transitions to Off.
    EXPECT_EQ(status_manager.Status().State(),
              DataSourceStatus::DataSourceState::kOff);
}

// ============================================================================
// Fallback and recovery
// ============================================================================

TEST(FDv2DataSystemTest, FallbackConditionFires_AdvancesToNextSynchronizer) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Primary returns Interrupted once and then stalls, leaving the fallback
    // condition's timer free to win the race.
    auto primary_sync = std::make_unique<MockSynchronizer>(
        std::vector<FDv2SourceResult>{
            FDv2SourceResult{FDv2SourceResult::Interrupted{
                FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kNetworkError,
                    /*status_code=*/0, "boom",
                    std::chrono::system_clock::now()},
            }},
        },
        /*closed_flag=*/nullptr, /*next_calls=*/nullptr,
        /*stall_after_results=*/true);
    auto primary_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(primary_sync));

    // Secondary returns Shutdown on first call, ending orchestration cleanly.
    auto secondary_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});
    auto secondary_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(secondary_sync));
    auto* secondary_factory_ptr = secondary_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(primary_factory));
    synchronizers.push_back(std::move(secondary_factory));

    auto fallback_factory =
        std::make_unique<FallbackConditionFactory>(ioc.get_executor(),
                                                   /*timeout=*/50ms);

    FDv2DataSystem ds({}, std::move(synchronizers), std::move(fallback_factory),
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // Fallback condition fired after Interrupted, so the orchestrator
    // advanced to the secondary.
    EXPECT_EQ(1, secondary_factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest, FallbackConditionOnLastSynchronizerWrapsToPrimary) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Two synchronizers, both Interrupted-then-stall on the first build.
    // The primary's second build returns Shutdown, which ends orchestration
    // cleanly once the wrap brings us back to the primary.
    std::vector<std::unique_ptr<IFDv2Synchronizer>> primary_sources;
    primary_sources.push_back(std::make_unique<MockSynchronizer>(
        std::vector<FDv2SourceResult>{
            FDv2SourceResult{FDv2SourceResult::Interrupted{
                FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kNetworkError,
                    /*status_code=*/0, "boom",
                    std::chrono::system_clock::now()},
            }},
        },
        /*closed_flag=*/nullptr, /*next_calls=*/nullptr,
        /*stall_after_results=*/true));
    primary_sources.push_back(
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{}));
    auto primary_factory = std::make_unique<MultiShotSynchronizerFactory>(
        std::move(primary_sources));
    auto* primary_factory_ptr = primary_factory.get();

    auto secondary_sync = std::make_unique<MockSynchronizer>(
        std::vector<FDv2SourceResult>{
            FDv2SourceResult{FDv2SourceResult::Interrupted{
                FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kNetworkError,
                    /*status_code=*/0, "boom",
                    std::chrono::system_clock::now()},
            }},
        },
        /*closed_flag=*/nullptr, /*next_calls=*/nullptr,
        /*stall_after_results=*/true);
    auto secondary_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(secondary_sync));
    auto* secondary_factory_ptr = secondary_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(primary_factory));
    synchronizers.push_back(std::move(secondary_factory));

    auto fallback_factory =
        std::make_unique<FallbackConditionFactory>(ioc.get_executor(),
                                                   /*timeout=*/5ms);

    FDv2DataSystem ds({}, std::move(synchronizers), std::move(fallback_factory),
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // Primary built twice: once at startup, once after the wrap.
    // Secondary built once: between the two primary builds.
    EXPECT_EQ(2, primary_factory_ptr->build_count_);
    EXPECT_EQ(1, secondary_factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest, RecoveryConditionResetsToFirstAvailable) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Two synchronizers, both Interrupted-then-stall. Recovery fires before
    // fallback on the secondary, so the orchestrator resets to the primary.
    // The primary's second build returns Shutdown to end the test cleanly.
    std::vector<std::unique_ptr<IFDv2Synchronizer>> primary_sources;
    primary_sources.push_back(std::make_unique<MockSynchronizer>(
        std::vector<FDv2SourceResult>{
            FDv2SourceResult{FDv2SourceResult::Interrupted{
                FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kNetworkError,
                    /*status_code=*/0, "boom",
                    std::chrono::system_clock::now()},
            }},
        },
        /*closed_flag=*/nullptr, /*next_calls=*/nullptr,
        /*stall_after_results=*/true));
    primary_sources.push_back(
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{}));
    auto primary_factory = std::make_unique<MultiShotSynchronizerFactory>(
        std::move(primary_sources));
    auto* primary_factory_ptr = primary_factory.get();

    auto secondary_sync = std::make_unique<MockSynchronizer>(
        std::vector<FDv2SourceResult>{
            FDv2SourceResult{FDv2SourceResult::Interrupted{
                FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kNetworkError,
                    /*status_code=*/0, "boom",
                    std::chrono::system_clock::now()},
            }},
        },
        /*closed_flag=*/nullptr, /*next_calls=*/nullptr,
        /*stall_after_results=*/true);
    auto secondary_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(secondary_sync));
    auto* secondary_factory_ptr = secondary_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(primary_factory));
    synchronizers.push_back(std::move(secondary_factory));

    // Recovery is shorter than fallback so it wins the race on the secondary.
    auto fallback_factory =
        std::make_unique<FallbackConditionFactory>(ioc.get_executor(),
                                                   /*timeout=*/20ms);
    auto recovery_factory =
        std::make_unique<RecoveryConditionFactory>(ioc.get_executor(),
                                                   /*timeout=*/5ms);

    FDv2DataSystem ds({}, std::move(synchronizers), std::move(fallback_factory),
                      std::move(recovery_factory), ioc.get_executor(),
                      &status_manager, logger);

    ds.Initialize();
    ioc.run();

    // Primary built twice: once at startup, once after recovery reset the
    // index. Secondary built once in between.
    EXPECT_EQ(2, primary_factory_ptr->build_count_);
    EXPECT_EQ(1, secondary_factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest, TerminalErrorsOnEverySynchronizerExhaustToOff) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Two synchronizers, each returning TerminalError on first Next. Block
    // marks each as unavailable; once both are blocked, NextSynchronizer
    // returns null and the orchestrator exhausts.
    auto primary_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{
            FDv2SourceResult{FDv2SourceResult::TerminalError{
                FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse, 401,
                    "unauthorized", std::chrono::system_clock::now()},
            }}});
    auto primary_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(primary_sync));

    auto secondary_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{
            FDv2SourceResult{FDv2SourceResult::TerminalError{
                FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse, 401,
                    "unauthorized", std::chrono::system_clock::now()},
            }}});
    auto secondary_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(secondary_sync));

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(primary_factory));
    synchronizers.push_back(std::move(secondary_factory));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    ds.Initialize();
    ioc.run();

    EXPECT_EQ(status_manager.Status().State(),
              DataSourceStatus::DataSourceState::kOff);
}

TEST(FDv2DataSystemTest, SingleSynchronizerHasNoFallbackArmed) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Single synchronizer: applies a ChangeSet (status -> Valid), then
    // returns Interrupted (status -> Interrupted), then stalls. A fallback
    // factory is configured, but with only one synchronizer Available the
    // orchestrator should arm no conditions, so the fallback never fires
    // and the orchestrator stays put rather than exhausting to kOff.
    std::vector<FDv2SourceResult> results;
    results.push_back(
        MakeFullChangeSetResult(ChangeSetData{}, MakeSelector(1, "state-1")));
    results.push_back(FDv2SourceResult{FDv2SourceResult::Interrupted{
        FDv2SourceResult::ErrorInfo{
            FDv2SourceResult::ErrorInfo::ErrorKind::kNetworkError,
            /*status_code=*/0, "boom", std::chrono::system_clock::now()},
    }});
    auto sync = std::make_unique<MockSynchronizer>(
        std::move(results), /*closed_flag=*/nullptr, /*next_calls=*/nullptr,
        /*stall_after_results=*/true);
    auto factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(sync));

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(factory));

    auto fallback_factory =
        std::make_unique<FallbackConditionFactory>(ioc.get_executor(),
                                                   /*timeout=*/5ms);

    FDv2DataSystem ds({}, std::move(synchronizers), std::move(fallback_factory),
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);

    // run_for is an upper bound; ioc returns as soon as work drains.
    ds.Initialize();
    ioc.run_for(500ms);

    EXPECT_EQ(DataSourceStatus::DataSourceState::kInterrupted,
              status_manager.Status().State());
}

// ============================================================================
// FDv1 fallback directive
// ============================================================================

TEST(FDv2DataSystemTest, SynchronizerFdv1FlagSwitchesToFdv1Adapter) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // FDv2 synchronizer emits a ChangeSet with the directive, then closes.
    auto fdv2_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{[]() {
            FDv2SourceResult r{FDv2SourceResult::ChangeSet{
                data_model::ChangeSet<ChangeSetData>{
                    data_model::ChangeSetType::kNone,
                    {},
                    data_model::Selector{}}}};
            r.fdv1_fallback =
                data_interfaces::FDv1FallbackDirective{std::chrono::seconds{0}};
            return r;
        }()});
    auto fdv2_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(fdv2_sync));

    // FDv1 adapter returns Shutdown when reached, ending orchestration.
    auto fdv1_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});
    auto fdv1_factory =
        std::make_unique<FDv1FallbackOneShotFactory>(std::move(fdv1_sync));
    auto* fdv1_factory_ptr = fdv1_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(fdv2_factory));
    synchronizers.push_back(std::move(fdv1_factory));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    EXPECT_EQ(1, fdv1_factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest,
     SynchronizerFdv1FlagWithoutAdapterDoesNotTransitionToOff) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Directive with TTL=0: indefinite, no automatic FDv2 retry.
    auto fdv2_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{[]() {
            FDv2SourceResult r{
                FDv2SourceResult::Interrupted{FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse,
                    /*status_code=*/418, "directive",
                    std::chrono::system_clock::now()}}};
            r.fdv1_fallback =
                data_interfaces::FDv1FallbackDirective{std::chrono::seconds{0}};
            return r;
        }()});
    auto fdv2_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(fdv2_sync));

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(fdv2_factory));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    EXPECT_NE(DataSourceStatus::DataSourceState::kOff,
              status_manager.Status().State());
}

TEST(FDv2DataSystemTest, InitializerFdv1FlagSwitchesToFdv1Adapter) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Initializer returns Interrupted with the directive set.
    FDv2SourceResult init_result{
        FDv2SourceResult::Interrupted{FDv2SourceResult::ErrorInfo{
            FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse,
            /*status_code=*/418, "directive",
            std::chrono::system_clock::now()}}};
    init_result.fdv1_fallback =
        data_interfaces::FDv1FallbackDirective{std::chrono::seconds{0}};
    auto initializer =
        std::make_unique<MockInitializer>(std::move(init_result));

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(
        std::make_unique<OneShotInitializerFactory>(std::move(initializer)));

    auto fdv2_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});
    auto fdv2_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(fdv2_sync));
    auto* fdv2_factory_ptr = fdv2_factory.get();

    auto fdv1_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});
    auto fdv1_factory =
        std::make_unique<FDv1FallbackOneShotFactory>(std::move(fdv1_sync));
    auto* fdv1_factory_ptr = fdv1_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(fdv2_factory));
    synchronizers.push_back(std::move(fdv1_factory));

    FDv2DataSystem ds(std::move(initializers), std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    // FDv2 synchronizer was skipped; FDv1 adapter was built and ran.
    EXPECT_EQ(0, fdv2_factory_ptr->build_count_);
    EXPECT_EQ(1, fdv1_factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest,
     InitializerChangeSetWithDirectiveAppliesBasisThenSwitches) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Initializer returns a Full changeset carrying a flag AND the directive.
    // The basis must be applied to the store before the orchestrator
    // transitions to the FDv1 fallback.
    data_model::Flag flag_a;
    flag_a.key = "flagA";
    flag_a.version = 1;

    FDv2SourceResult init_result = MakeFullChangeSetResult(
        ChangeSetData{
            ItemChange{"flagA", data_model::FlagDescriptor(flag_a)},
        },
        MakeSelector(1, "state-1"));
    init_result.fdv1_fallback =
        data_interfaces::FDv1FallbackDirective{std::chrono::seconds{0}};

    auto initializer =
        std::make_unique<MockInitializer>(std::move(init_result));

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(
        std::make_unique<OneShotInitializerFactory>(std::move(initializer)));

    auto fdv2_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});
    auto fdv2_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(fdv2_sync));
    auto* fdv2_factory_ptr = fdv2_factory.get();

    auto fdv1_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});
    auto fdv1_factory =
        std::make_unique<FDv1FallbackOneShotFactory>(std::move(fdv1_sync));
    auto* fdv1_factory_ptr = fdv1_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(fdv2_factory));
    synchronizers.push_back(std::move(fdv1_factory));

    FDv2DataSystem ds(std::move(initializers), std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    // Basis applied before the switch.
    EXPECT_TRUE(ds.Initialized());
    auto fetched = ds.GetFlag("flagA");
    ASSERT_TRUE(fetched);
    EXPECT_EQ(1u, fetched->version);

    // FDv2 synchronizer skipped; FDv1 adapter built and ran.
    EXPECT_EQ(0, fdv2_factory_ptr->build_count_);
    EXPECT_EQ(1, fdv1_factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest,
     InitializerChangeSetWithDirectiveAndNoFDv2SynchronizerDoesNotSwitch) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Initializer returns a Full changeset carrying a flag AND the directive.
    // Only the FDv1 fallback is configured, so the directive is ignored.
    data_model::Flag flag_a;
    flag_a.key = "flagA";
    flag_a.version = 1;

    FDv2SourceResult init_result = MakeFullChangeSetResult(
        ChangeSetData{
            ItemChange{"flagA", data_model::FlagDescriptor(flag_a)},
        },
        MakeSelector(1, "state-1"));
    init_result.fdv1_fallback =
        data_interfaces::FDv1FallbackDirective{std::chrono::seconds{0}};

    auto initializer =
        std::make_unique<MockInitializer>(std::move(init_result));

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(
        std::make_unique<OneShotInitializerFactory>(std::move(initializer)));

    auto fdv1_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});
    auto fdv1_factory =
        std::make_unique<FDv1FallbackOneShotFactory>(std::move(fdv1_sync));
    auto* fdv1_factory_ptr = fdv1_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(fdv1_factory));

    FDv2DataSystem ds(std::move(initializers), std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    // Basis applied; the data system stays valid.
    EXPECT_TRUE(ds.Initialized());
    auto fetched = ds.GetFlag("flagA");
    ASSERT_TRUE(fetched);
    EXPECT_EQ(1u, fetched->version);
    EXPECT_EQ(DataSourceStatus::DataSourceState::kValid,
              status_manager.Status().State());

    // FDv1 adapter never built.
    EXPECT_EQ(0, fdv1_factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest,
     InitializerErrorWithDirectiveAndNoFDv2SynchronizerDoesNotSwitch) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // Initializer returns Interrupted with the directive set. Only the FDv1
    // fallback is configured, so the directive is ignored.
    FDv2SourceResult init_result{
        FDv2SourceResult::Interrupted{FDv2SourceResult::ErrorInfo{
            FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse,
            /*status_code=*/500, "directive",
            std::chrono::system_clock::now()}}};
    init_result.fdv1_fallback =
        data_interfaces::FDv1FallbackDirective{std::chrono::seconds{0}};
    auto initializer =
        std::make_unique<MockInitializer>(std::move(init_result));

    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(
        std::make_unique<OneShotInitializerFactory>(std::move(initializer)));

    auto fdv1_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});
    auto fdv1_factory =
        std::make_unique<FDv1FallbackOneShotFactory>(std::move(fdv1_sync));
    auto* fdv1_factory_ptr = fdv1_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(fdv1_factory));

    FDv2DataSystem ds(std::move(initializers), std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    // FDv1 adapter never built. With no data and no FDv2 synchronizer, the
    // data system ends as it does when every initializer fails.
    EXPECT_EQ(0, fdv1_factory_ptr->build_count_);
    EXPECT_FALSE(ds.Initialized());
    EXPECT_EQ(DataSourceStatus::DataSourceState::kOff,
              status_manager.Status().State());
}

TEST(FDv2DataSystemTest, DirectiveTtlElapseRebuildsFDv2) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // First build: source emits the directive with a 1s TTL. Second build
    // (after the TTL elapses): source returns no results, so MockSynchronizer
    // emits Shutdown and orchestration ends.
    auto first_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{[]() {
            FDv2SourceResult r{
                FDv2SourceResult::Interrupted{FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse,
                    /*status_code=*/418, "directive",
                    std::chrono::system_clock::now()}}};
            r.fdv1_fallback =
                data_interfaces::FDv1FallbackDirective{std::chrono::seconds{1}};
            return r;
        }()});
    auto second_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{});

    std::vector<std::unique_ptr<IFDv2Synchronizer>> sources;
    sources.push_back(std::move(first_sync));
    sources.push_back(std::move(second_sync));
    auto factory =
        std::make_unique<MultiShotSynchronizerFactory>(std::move(sources));
    auto* factory_ptr = factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(factory));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    EXPECT_EQ(2, factory_ptr->build_count_);
}

TEST(FDv2DataSystemTest, FDv2RecoveryAfterTtlAcceptsValidData) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // First build: emits directive with 1s TTL. Second build (recovery):
    // emits a valid ChangeSet without the directive.
    auto first_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{[]() {
            FDv2SourceResult r{
                FDv2SourceResult::Interrupted{FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse,
                    /*status_code=*/418, "directive",
                    std::chrono::system_clock::now()}}};
            r.fdv1_fallback =
                data_interfaces::FDv1FallbackDirective{std::chrono::seconds{1}};
            return r;
        }()});

    data_model::Flag flag_a;
    flag_a.key = "flagA";
    flag_a.version = 1;

    auto second_sync = std::make_unique<MockSynchronizer>(
        std::vector<FDv2SourceResult>{MakeFullChangeSetResult(
            ChangeSetData{
                ItemChange{"flagA", data_model::FlagDescriptor(flag_a)},
            },
            MakeSelector(1, "state-1"))});

    std::vector<std::unique_ptr<IFDv2Synchronizer>> sources;
    sources.push_back(std::move(first_sync));
    sources.push_back(std::move(second_sync));
    auto factory =
        std::make_unique<MultiShotSynchronizerFactory>(std::move(sources));
    auto* factory_ptr = factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(factory));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    // FDv2 was rebuilt after the TTL elapsed, the new ChangeSet was applied,
    // and the data system is in the valid state.
    EXPECT_EQ(2, factory_ptr->build_count_);
    EXPECT_TRUE(ds.Initialized());
    EXPECT_EQ(DataSourceStatus::DataSourceState::kValid,
              status_manager.Status().State());
    auto fetched = ds.GetFlag("flagA");
    ASSERT_TRUE(fetched);
}

TEST(FDv2DataSystemTest, FDv1SourceSelfDirectiveDoesNotRebuildFDv1) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    // FDv2 source emits a ChangeSet with the directive, switching to the
    // FDv1 fallback.
    auto fdv2_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{[]() {
            FDv2SourceResult r{FDv2SourceResult::ChangeSet{
                data_model::ChangeSet<ChangeSetData>{
                    data_model::ChangeSetType::kNone,
                    {},
                    data_model::Selector{}}}};
            r.fdv1_fallback =
                data_interfaces::FDv1FallbackDirective{std::chrono::seconds{0}};
            return r;
        }()});
    auto fdv2_factory =
        std::make_unique<OneShotSynchronizerFactory>(std::move(fdv2_sync));

    // FDv1 source then emits a result also carrying the directive. Once
    // FDv1 is active, the directive is silently ignored and the source is
    // not rebuilt.
    auto fdv1_sync =
        std::make_unique<MockSynchronizer>(std::vector<FDv2SourceResult>{[]() {
            FDv2SourceResult r{
                FDv2SourceResult::Interrupted{FDv2SourceResult::ErrorInfo{
                    FDv2SourceResult::ErrorInfo::ErrorKind::kErrorResponse,
                    /*status_code=*/418, "self-trigger",
                    std::chrono::system_clock::now()}}};
            r.fdv1_fallback =
                data_interfaces::FDv1FallbackDirective{std::chrono::seconds{0}};
            return r;
        }()});
    auto fdv1_factory =
        std::make_unique<FDv1FallbackOneShotFactory>(std::move(fdv1_sync));
    auto* fdv1_factory_ptr = fdv1_factory.get();

    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(std::move(fdv2_factory));
    synchronizers.push_back(std::move(fdv1_factory));

    FDv2DataSystem ds({}, std::move(synchronizers),
                      /*fallback_condition_factory=*/nullptr,
                      /*recovery_condition_factory=*/nullptr,
                      ioc.get_executor(), &status_manager, logger);
    ds.Initialize();
    ioc.run();

    EXPECT_EQ(1, fdv1_factory_ptr->build_count_);
}

// ============================================================================
// Destruction protocol: in-flight orchestration
// ============================================================================
//
// The destructor contract (fdv2_data_system.hpp) requires the destructor to
// cancel in-flight orchestration (close the active source) without firing
// any continuation against the destroyed object. The caller's responsibility
// is to ensure the executor is no longer running by the time destruction
// begins; the orchestrator's responsibility is to leave nothing dangling.
// These two tests pin that contract for both phases.

TEST(FDv2DataSystemTest, Destructor_WithInFlightInitializer_ClosesSource) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    bool initializer_closed = false;

    auto initializer =
        std::make_unique<StalledInitializer>(&initializer_closed);
    std::vector<std::unique_ptr<IFDv2InitializerFactory>> initializers;
    initializers.push_back(
        std::make_unique<OneShotInitializerFactory>(std::move(initializer)));

    {
        FDv2DataSystem ds(std::move(initializers), {},
                          /*fallback_condition_factory=*/nullptr,
                          /*recovery_condition_factory=*/nullptr,
                          ioc.get_executor(), &status_manager, logger);
        ds.Initialize();
        // RunNextInitializer runs, builds the source, calls Run().Then(...).
        // Run() returns an unresolved Future; the orchestrator's continuation
        // is registered but will never fire. ioc has no more pending work.
        ioc.run();
    }
    // ~FDv2DataSystem ran with the initializer's Future still unresolved.

    EXPECT_TRUE(initializer_closed);
}

TEST(FDv2DataSystemTest, Destructor_WithInFlightSynchronizer_ClosesSource) {
    auto logger = MakeNullLogger();
    boost::asio::io_context ioc;
    data_components::DataSourceStatusManager status_manager;

    bool synchronizer_closed = false;

    auto synchronizer =
        std::make_unique<StalledSynchronizer>(&synchronizer_closed);
    std::vector<std::unique_ptr<IFDv2SynchronizerFactory>> synchronizers;
    synchronizers.push_back(
        std::make_unique<OneShotSynchronizerFactory>(std::move(synchronizer)));

    {
        FDv2DataSystem ds({}, std::move(synchronizers),
                          /*fallback_condition_factory=*/nullptr,
                          /*recovery_condition_factory=*/nullptr,
                          ioc.get_executor(), &status_manager, logger);
        ds.Initialize();
        // No initializers -> RunNextInitializer immediately exhausts ->
        // StartSynchronizers builds the synchronizer and calls Next().
        // Next() returns an unresolved Future; orchestration is mid-flight.
        ioc.run();
    }

    EXPECT_TRUE(synchronizer_closed);
}
