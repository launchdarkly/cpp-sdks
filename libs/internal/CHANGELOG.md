# Changelog

## [0.16.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.16.2...launchdarkly-cpp-internal-v0.16.3) (2026-12-23)


### Bug Fixes

* Don't engage the FDv1 fallback when no FDv2 synchronizer is configured ([#680](https://github.com/launchdarkly/cpp-sdks/issues/680)) ([abb4e7a](https://github.com/launchdarkly/cpp-sdks/commit/abb4e7a5c77362d1a6357fe5a31128f65f3a2e58))
* Prevent CURL networking requests from failing on libcurl 8.22 and later ([#673](https://github.com/launchdarkly/cpp-sdks/issues/673)) ([9c67722](https://github.com/launchdarkly/cpp-sdks/commit/9c67722ab4ee8a2e87290382098f9f623741653a))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-networking bumped from 0.2.1 to 0.2.2

## [0.16.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.16.1...launchdarkly-cpp-internal-v0.16.2) (2026-11-18)


### Bug Fixes

* Clear selectorless FDv2 state in client and server SDKs ([#640](https://github.com/launchdarkly/cpp-sdks/issues/640)) ([6d755d9](https://github.com/launchdarkly/cpp-sdks/commit/6d755d9160bfe2d3a299cf8c442d6516758fed54))

## [0.16.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.16.0...launchdarkly-cpp-internal-v0.16.1) (2026-11-18)


### Bug Fixes

* Use the first and last evaluation times as the summary event start and end dates ([#652](https://github.com/launchdarkly/cpp-sdks/issues/652)) ([cbb6bfa](https://github.com/launchdarkly/cpp-sdks/commit/cbb6bfae4bb39d657323d6d82f3fb93d150d647f))

## [0.16.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.15.0...launchdarkly-cpp-internal-v0.16.0) (2026-11-04)


### Features

* Add the FDv2 data source orchestrator to the client SDK ([#612](https://github.com/launchdarkly/cpp-sdks/issues/612)) ([7633334](https://github.com/launchdarkly/cpp-sdks/commit/7633334e8e7e9d01e9d573890c0bf6b9c06cd880))

## [0.15.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.14.2...launchdarkly-cpp-internal-v0.15.0) (2026-09-24)


### Features

* Add FDv2 polling sources to the client ([#610](https://github.com/launchdarkly/cpp-sdks/issues/610)) ([9a2f9a3](https://github.com/launchdarkly/cpp-sdks/commit/9a2f9a3c87c35f5a5dc958f646b7b16e50cc96ff))
* Translate FDv2 changesets into client flag changes ([#606](https://github.com/launchdarkly/cpp-sdks/issues/606)) ([61a248f](https://github.com/launchdarkly/cpp-sdks/commit/61a248f0c547d3e2ecb29f97b45d611a5bb78ad0))


### Bug Fixes

* Parse the event Date header in the classic locale ([#604](https://github.com/launchdarkly/cpp-sdks/issues/604)) ([8c0d6a8](https://github.com/launchdarkly/cpp-sdks/commit/8c0d6a8064a28c51b06c7512988ef478c90118f6))

## [0.14.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.14.1...launchdarkly-cpp-internal-v0.14.2) (2026-08-04)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-networking bumped from 0.2.0 to 0.2.1

## [0.14.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.14.0...launchdarkly-cpp-internal-v0.14.1) (2026-07-24)


### Bug Fixes

* Redact anonymous context attributes in server-side custom events ([#583](https://github.com/launchdarkly/cpp-sdks/issues/583)) ([55f7eaf](https://github.com/launchdarkly/cpp-sdks/commit/55f7eaf60ec7e615e0ba11b60323db3743217488))

## [0.14.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.13.0...launchdarkly-cpp-internal-v0.14.0) (2026-06-29)


### Features

* add internal BigSegmentStoreWrapper with caching and status polling ([#543](https://github.com/launchdarkly/cpp-sdks/issues/543)) ([47fa5c2](https://github.com/launchdarkly/cpp-sdks/commit/47fa5c25054372fa3fca2b2149a0695866316e87))
* orchestrator switches to FDv1 fallback on directive ([#539](https://github.com/launchdarkly/cpp-sdks/issues/539)) ([44f2522](https://github.com/launchdarkly/cpp-sdks/commit/44f2522d56227fd4d2d0b8f84592c5ef8e51a532))


### Bug Fixes

* FDv2 fixes surfaced by v3 contract test harness ([#547](https://github.com/launchdarkly/cpp-sdks/issues/547)) ([e9c3c04](https://github.com/launchdarkly/cpp-sdks/commit/e9c3c04f83a5d16520c4790afa540262a17614cf))
* handle FDv2 intentCode none as listening, reject unknown codes ([#555](https://github.com/launchdarkly/cpp-sdks/issues/555)) ([42e8ecd](https://github.com/launchdarkly/cpp-sdks/commit/42e8ecd3282279e7b7937bb31df75f94a324cfb3))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-common bumped from 1.11.0 to 1.12.0

## [0.13.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.12.1...launchdarkly-cpp-internal-v0.13.0) (2025-11-03)


### Features

* Add proxy support when using CURL networking. ([c9a6b17](https://github.com/launchdarkly/cpp-sdks/commit/c9a6b17aa7673c7b2b5f984b3e7027153ab1d16c))
* Add support for CURL networking. ([c9a6b17](https://github.com/launchdarkly/cpp-sdks/commit/c9a6b17aa7673c7b2b5f984b3e7027153ab1d16c))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.10.0 to 1.11.0
    * launchdarkly-cpp-networking bumped from 0.1.0 to 0.2.0

## [0.12.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.12.0...launchdarkly-cpp-internal-v0.12.1) (2025-10-10)


### Bug Fixes

* Ensure that serialization of a variation or rollout uses the correct overload. ([#483](https://github.com/launchdarkly/cpp-sdks/issues/483)) ([b598803](https://github.com/launchdarkly/cpp-sdks/commit/b5988039e986ea50c5a165bd5c388f205a7876bd))

## [0.12.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.11.0...launchdarkly-cpp-internal-v0.12.0) (2025-06-04)


### Features

* Inline context for custom events ([#477](https://github.com/launchdarkly/cpp-sdks/issues/477)) ([6a96b13](https://github.com/launchdarkly/cpp-sdks/commit/6a96b135a2a02535c767de44b903ea51d905b1a3))

## [0.11.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.10.1...launchdarkly-cpp-internal-v0.11.0) (2025-05-02)


### Features

* generate events for flag prerequisites ([#465](https://github.com/launchdarkly/cpp-sdks/issues/465)) ([30378a1](https://github.com/launchdarkly/cpp-sdks/commit/30378a10b97ac46591ffd6fd3db43be14a60fad6))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.9.0 to 1.10.0

## [0.10.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.10.0...launchdarkly-cpp-internal-v0.10.1) (2025-01-28)


### Bug Fixes

* Remove type alias import for JSON system_error that was removed in boost 1.87. ([c0ef518](https://github.com/launchdarkly/cpp-sdks/commit/c0ef518b79d50adfea8c9dabb6061d70119d34b6))
* Remove vendored boost file to compile with boost 1.87. ([c0ef518](https://github.com/launchdarkly/cpp-sdks/commit/c0ef518b79d50adfea8c9dabb6061d70119d34b6))
* Update usage of the steady_timer to be compatible with boost 1.87. ([c0ef518](https://github.com/launchdarkly/cpp-sdks/commit/c0ef518b79d50adfea8c9dabb6061d70119d34b6))

## [0.10.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.9.0...launchdarkly-cpp-internal-v0.10.0) (2024-11-08)


### Features

* expose prerequisite relations in AllFlags API ([#463](https://github.com/launchdarkly/cpp-sdks/issues/463)) ([56de5f5](https://github.com/launchdarkly/cpp-sdks/commit/56de5f5e8b1a9f44dab79544fc2954abb50b8b88))

## [0.9.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.8.3...launchdarkly-cpp-internal-v0.9.0) (2024-10-30)


### Features

* add LDValue_SerializeJSON C binding ([90eb880](https://github.com/launchdarkly/cpp-sdks/commit/90eb880b7b769ba491c9da5734f5db7eda31f15e))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.8.0 to 1.9.0

## [0.8.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.8.2...launchdarkly-cpp-internal-v0.8.3) (2024-10-01)


### Bug Fixes

* improve handling of streaming error state changes/logging ([#439](https://github.com/launchdarkly/cpp-sdks/issues/439)) ([04e7e0e](https://github.com/launchdarkly/cpp-sdks/commit/04e7e0ef64b1933a63ad8d071a0a8f95ce666dc8))

## [0.8.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.8.1...launchdarkly-cpp-internal-v0.8.2) (2024-09-04)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.7.0 to 1.8.0

## [0.8.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.8.0...launchdarkly-cpp-internal-v0.8.1) (2024-06-11)


### Bug Fixes

* Summarizer::VariationKey operator&lt; was unsound ([#412](https://github.com/launchdarkly/cpp-sdks/issues/412)) ([57f45b2](https://github.com/launchdarkly/cpp-sdks/commit/57f45b2fd4c73a9b3ed6a0e32a3c5235359f71d7))

## [0.8.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.7.0...launchdarkly-cpp-internal-v0.8.0) (2024-05-30)


### Features

* specify a custom CA file for TLS peer verification ([#409](https://github.com/launchdarkly/cpp-sdks/issues/409)) ([857dd28](https://github.com/launchdarkly/cpp-sdks/commit/857dd2824f725ee837737130321121595d95d67c))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.6.0 to 1.7.0

## [0.7.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.6.1...launchdarkly-cpp-internal-v0.7.0) (2024-05-13)


### Features

* add ability to skip TLS peer verification ([#399](https://github.com/launchdarkly/cpp-sdks/issues/399)) ([0422d35](https://github.com/launchdarkly/cpp-sdks/commit/0422d355a9af0af5225e8d60cb853f9d5cf0c35f))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.5.0 to 1.6.0

## [0.6.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.6.0...launchdarkly-cpp-internal-v0.6.1) (2024-04-05)


### Bug Fixes

* handle service endpoints with custom ports correctly ([#389](https://github.com/launchdarkly/cpp-sdks/issues/389)) ([f0114e3](https://github.com/launchdarkly/cpp-sdks/commit/f0114e304756fcd606537ffd609f398606cb728f))

## [0.6.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.5.4...launchdarkly-cpp-internal-v0.6.0) (2024-03-18)


### Features

* always inline contexts for feature events ([#362](https://github.com/launchdarkly/cpp-sdks/issues/362)) ([bc77e89](https://github.com/launchdarkly/cpp-sdks/commit/bc77e89d1bf5b2294e2b384363b32734fd1f75db))
* redact anonymous attributes within feature events ([#363](https://github.com/launchdarkly/cpp-sdks/issues/363)) ([85fe237](https://github.com/launchdarkly/cpp-sdks/commit/85fe2376a0a5f6ee620e3af7a7d57ab19b1933f8))


### Bug Fixes

* handle omitted evaluation result value when deserializing client-side JSON payload ([#368](https://github.com/launchdarkly/cpp-sdks/issues/368)) ([334ea51](https://github.com/launchdarkly/cpp-sdks/commit/334ea51ce18e6945ae49edfbdfff7807964c28fd))

## [0.5.4](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.5.3...launchdarkly-cpp-internal-v0.5.4) (2023-12-26)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.4.0 to 1.5.0



## [0.5.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.5.2...launchdarkly-cpp-internal-v0.5.3) (2023-12-22)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.3.0 to 1.4.0

## [0.5.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.5.1...launchdarkly-cpp-internal-v0.5.2) (2023-12-21)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.2.0 to 1.3.0

## [0.5.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.5.0...launchdarkly-cpp-internal-v0.5.1) (2023-12-13)

### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.1.0 to 1.2.0

## [0.5.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.4.0...launchdarkly-cpp-internal-v0.5.0) (2023-12-04)


### Features

* server-side data system ([#304](https://github.com/launchdarkly/cpp-sdks/issues/304)) ([9a3737d](https://github.com/launchdarkly/cpp-sdks/commit/9a3737d09b1e1e57e5c7e6d30fb0c92f606d284c))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 1.0.0 to 1.1.0

## [0.4.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.3.0...launchdarkly-cpp-internal-v0.4.0) (2023-11-29)


### Features

* omit empty items from data model JSON serialization ([#309](https://github.com/launchdarkly/cpp-sdks/issues/309)) ([9141732](https://github.com/launchdarkly/cpp-sdks/commit/9141732e7ec1c42481e52f61da3d726740f17595))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 0.5.0 to 1.0.0

## [0.3.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.2.0...launchdarkly-cpp-internal-v0.3.0) (2023-10-23)


### Features

* server-side SDK  ([#160](https://github.com/launchdarkly/cpp-sdks/issues/160)) ([75eece3](https://github.com/launchdarkly/cpp-sdks/commit/75eece3a46870fdb6bf4384c112700558099c4d1))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 0.4.0 to 0.5.0

## [0.2.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.1.11...launchdarkly-cpp-internal-v0.2.0) (2023-10-13)


### Features

* clean up LD CMake variables & allow for OpenSSL dynamic link ([#255](https://github.com/launchdarkly/cpp-sdks/issues/255)) ([ed23c9a](https://github.com/launchdarkly/cpp-sdks/commit/ed23c9a347665529a09d18111bb9d3b699381728))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 0.3.7 to 0.4.0

## [0.1.11](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.1.10...launchdarkly-cpp-internal-v0.1.11) (2023-10-11)


### Bug Fixes

* treat warnings as errors in CI ([#253](https://github.com/launchdarkly/cpp-sdks/issues/253)) ([7f4f168](https://github.com/launchdarkly/cpp-sdks/commit/7f4f168f47619d7fa8b8952feade485261c69049))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 0.3.6 to 0.3.7

## [0.1.10](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.1.9...launchdarkly-cpp-internal-v0.1.10) (2023-09-21)


### Bug Fixes

* catch exception if en_US.utf8-locale missing when parsing datetime headers ([#251](https://github.com/launchdarkly/cpp-sdks/issues/251)) ([eb2a8f0](https://github.com/launchdarkly/cpp-sdks/commit/eb2a8f093996361541e11659165cbecc94c15346))

## [0.1.5](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-internal-v0.1.4...launchdarkly-cpp-internal-v0.1.5) (2023-06-30)


### Bug Fixes

* Fix compilation with boost 1.82. ([#157](https://github.com/launchdarkly/cpp-sdks/issues/157)) ([868e9a6](https://github.com/launchdarkly/cpp-sdks/commit/868e9a647487fa78b3316d2d8f6b2c6728903b48))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 0.3.1 to 0.3.2

## 0.1.0 (2023-05-24)


### Features

* Add support for logging configuration. ([#88](https://github.com/launchdarkly/cpp-sdks/issues/88)) ([6516711](https://github.com/launchdarkly/cpp-sdks/commit/651671100570a46135ed37219e2b6b55e2311b42))
* Add the ability to persist and restore flag configuration. ([#93](https://github.com/launchdarkly/cpp-sdks/issues/93)) ([c50e0d1](https://github.com/launchdarkly/cpp-sdks/commit/c50e0d15da0c449caade91df33c2a125298904cf))
* implement Identify method ([#89](https://github.com/launchdarkly/cpp-sdks/issues/89)) ([6ab8e82](https://github.com/launchdarkly/cpp-sdks/commit/6ab8e82522ae9eadb4a6c0db60b4d867da34c472))
* implement remaining config C bindings ([#90](https://github.com/launchdarkly/cpp-sdks/issues/90)) ([1b1e66a](https://github.com/launchdarkly/cpp-sdks/commit/1b1e66aee27b1e09e630072dbc5abed29f4de6a3))
* Include version in user-agent. ([#98](https://github.com/launchdarkly/cpp-sdks/issues/98)) ([a33daac](https://github.com/launchdarkly/cpp-sdks/commit/a33daac78b5e64c3419a4a97bf29b638b679784c))
* Reorganize code to better facilitate encapsulation. ([#87](https://github.com/launchdarkly/cpp-sdks/issues/87)) ([94f94ae](https://github.com/launchdarkly/cpp-sdks/commit/94f94aee4b8961a3001afd39f936e9c744fd9759))
* Update windows static builds. ([#103](https://github.com/launchdarkly/cpp-sdks/issues/103)) ([5d08380](https://github.com/launchdarkly/cpp-sdks/commit/5d0838099f7a99de49a604a9b5133325959705ff))
* Use object libraries. ([#99](https://github.com/launchdarkly/cpp-sdks/issues/99)) ([1d848e5](https://github.com/launchdarkly/cpp-sdks/commit/1d848e552def961a0468bfb6bab33cb1c4a86d3b))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-common bumped from 0.0.0 to 0.1.0
