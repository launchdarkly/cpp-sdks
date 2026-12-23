# Changelog

## [3.13.4](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.13.3...launchdarkly-cpp-client-v3.13.4) (2026-12-23)


### Bug Fixes

* Drop Track calls with a NaN or infinite metric value ([#664](https://github.com/launchdarkly/cpp-sdks/issues/664)) ([64239d9](https://github.com/launchdarkly/cpp-sdks/commit/64239d94753558422e98b9d76c40563961773cbd))
* Return the default value for a flag that has no value ([#677](https://github.com/launchdarkly/cpp-sdks/issues/677)) ([c9c55bb](https://github.com/launchdarkly/cpp-sdks/commit/c9c55bbf29a89e61b4193798de26d0ea667db238))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.16.2 to 0.16.3
    * @launchdarkly/cpp-sse-client bumped from 0.8.0 to 0.8.1

## [3.13.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.13.2...launchdarkly-cpp-client-v3.13.3) (2026-11-18)


### Bug Fixes

* Clear selectorless FDv2 state in client and server SDKs ([#640](https://github.com/launchdarkly/cpp-sdks/issues/640)) ([6d755d9](https://github.com/launchdarkly/cpp-sdks/commit/6d755d9160bfe2d3a299cf8c442d6516758fed54))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.16.1 to 0.16.2

## [3.13.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.13.1...launchdarkly-cpp-client-v3.13.2) (2026-11-18)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.16.0 to 0.16.1

## [3.13.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.13.0...launchdarkly-cpp-client-v3.13.1) (2026-11-17)


### Bug Fixes

* Send the flag version and a WRONG_TYPE reason in analytics events when a typed evaluation has the wrong type ([#644](https://github.com/launchdarkly/cpp-sdks/issues/644)) ([95f99ed](https://github.com/launchdarkly/cpp-sdks/commit/95f99ed095a40e9d4a17aab6c17740d17cac9b55))

## [3.13.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.12.0...launchdarkly-cpp-client-v3.13.0) (2026-11-04)


### Features

* Add the FDv2 cache initializer and per-context freshness to the client ([#613](https://github.com/launchdarkly/cpp-sdks/issues/613)) ([a33e3f0](https://github.com/launchdarkly/cpp-sdks/commit/a33e3f049926c18b7d2b89cc6d5a7416e92695d6))
* Add the FDv2 data source orchestrator to the client SDK ([#612](https://github.com/launchdarkly/cpp-sdks/issues/612)) ([7633334](https://github.com/launchdarkly/cpp-sdks/commit/7633334e8e7e9d01e9d573890c0bf6b9c06cd880))


### Bug Fixes

* Prevent the C API from swapping track data and metric values ([#639](https://github.com/launchdarkly/cpp-sdks/issues/639)) ([b363019](https://github.com/launchdarkly/cpp-sdks/commit/b3630194b995357b85bf94285213b87a7d164f63))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.15.0 to 0.16.0

## [3.12.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.11.4...launchdarkly-cpp-client-v3.12.0) (2026-09-24)


### Features

* Add FDv2 initializer and synchronizer interfaces to the client ([#609](https://github.com/launchdarkly/cpp-sdks/issues/609)) ([d6c7fe2](https://github.com/launchdarkly/cpp-sdks/commit/d6c7fe2ac6df6840039ed93b45428774181d9768))
* Add FDv2 polling sources to the client ([#610](https://github.com/launchdarkly/cpp-sdks/issues/610)) ([9a2f9a3](https://github.com/launchdarkly/cpp-sdks/commit/9a2f9a3c87c35f5a5dc958f646b7b16e50cc96ff))
* Add the FDv2 streaming synchronizer to the client SDK ([#611](https://github.com/launchdarkly/cpp-sdks/issues/611)) ([edf0e4f](https://github.com/launchdarkly/cpp-sdks/commit/edf0e4f68af8095e2102b3419ebad06824034970))
* Apply FDv2 changesets to the client flag store transactionally ([#607](https://github.com/launchdarkly/cpp-sdks/issues/607)) ([5fb0c75](https://github.com/launchdarkly/cpp-sdks/commit/5fb0c7581d3bdef2922df323ed132072c4dfabed))
* Translate FDv2 changesets into client flag changes ([#606](https://github.com/launchdarkly/cpp-sdks/issues/606)) ([61a248f](https://github.com/launchdarkly/cpp-sdks/commit/61a248f0c547d3e2ecb29f97b45d611a5bb78ad0))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.14.2 to 0.15.0
    * @launchdarkly/cpp-sse-client bumped from 0.7.1 to 0.8.0

## [3.11.4](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.11.3...launchdarkly-cpp-client-v3.11.4) (2026-08-04)


### Bug Fixes

* add defensive cycle guard to prerequisite evaluation ([#582](https://github.com/launchdarkly/cpp-sdks/issues/582)) ([c43057c](https://github.com/launchdarkly/cpp-sdks/commit/c43057c7b2d3578959d97198a6a7a5a354077527))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.14.1 to 0.14.2
    * @launchdarkly/cpp-sse-client bumped from 0.7.0 to 0.7.1

## [3.11.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.11.2...launchdarkly-cpp-client-v3.11.3) (2026-07-24)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.14.0 to 0.14.1

## [3.11.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.11.1...launchdarkly-cpp-client-v3.11.2) (2026-06-29)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.13.0 to 0.14.0
    * @launchdarkly/cpp-common bumped from 1.11.0 to 1.12.0
    * @launchdarkly/cpp-sse-client bumped from 0.6.1 to 0.7.0

## [3.11.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.11.0...launchdarkly-cpp-client-v3.11.1) (2025-11-12)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.6.0 to 0.6.1

## [3.11.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.10.1...launchdarkly-cpp-client-v3.11.0) (2025-11-03)


### Features

* Add proxy support when using CURL networking. ([c9a6b17](https://github.com/launchdarkly/cpp-sdks/commit/c9a6b17aa7673c7b2b5f984b3e7027153ab1d16c))
* Add support for CURL networking. ([c9a6b17](https://github.com/launchdarkly/cpp-sdks/commit/c9a6b17aa7673c7b2b5f984b3e7027153ab1d16c))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.12.1 to 0.13.0
    * launchdarkly-cpp-common bumped from 1.10.0 to 1.11.0
    * launchdarkly-cpp-sse-client bumped from 0.5.5 to 0.6.0

## [3.10.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.10.0...launchdarkly-cpp-client-v3.10.1) (2025-10-10)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.12.0 to 0.12.1

## [3.10.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.9.0...launchdarkly-cpp-client-v3.10.0) (2025-06-04)


### Features

* Inline context for custom events ([#477](https://github.com/launchdarkly/cpp-sdks/issues/477)) ([6a96b13](https://github.com/launchdarkly/cpp-sdks/commit/6a96b135a2a02535c767de44b903ea51d905b1a3))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.11.0 to 0.12.0

## [3.9.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.8.2...launchdarkly-cpp-client-v3.9.0) (2025-05-02)


### Features

* generate events for flag prerequisites ([#465](https://github.com/launchdarkly/cpp-sdks/issues/465)) ([30378a1](https://github.com/launchdarkly/cpp-sdks/commit/30378a10b97ac46591ffd6fd3db43be14a60fad6))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.10.1 to 0.11.0
    * launchdarkly-cpp-common bumped from 1.9.0 to 1.10.0

## [3.8.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.8.1...launchdarkly-cpp-client-v3.8.2) (2025-01-28)


### Bug Fixes

* Change notification consistency. ([#473](https://github.com/launchdarkly/cpp-sdks/issues/473)) ([45fd755](https://github.com/launchdarkly/cpp-sdks/commit/45fd755171aeadd0055a474aa4975f92c15d56fd))
* Remove type alias import for JSON system_error that was removed in boost 1.87. ([c0ef518](https://github.com/launchdarkly/cpp-sdks/commit/c0ef518b79d50adfea8c9dabb6061d70119d34b6))
* Remove vendored boost file to compile with boost 1.87. ([c0ef518](https://github.com/launchdarkly/cpp-sdks/commit/c0ef518b79d50adfea8c9dabb6061d70119d34b6))
* Update usage of the steady_timer to be compatible with boost 1.87. ([c0ef518](https://github.com/launchdarkly/cpp-sdks/commit/c0ef518b79d50adfea8c9dabb6061d70119d34b6))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.10.0 to 0.10.1
    * launchdarkly-cpp-sse-client bumped from 0.5.4 to 0.5.5

## [3.8.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.8.0...launchdarkly-cpp-client-v3.8.1) (2024-11-08)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.9.0 to 0.10.0

## [3.8.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.7.1...launchdarkly-cpp-client-v3.8.0) (2024-10-30)


### Features

* add LDValue_SerializeJSON C binding ([90eb880](https://github.com/launchdarkly/cpp-sdks/commit/90eb880b7b769ba491c9da5734f5db7eda31f15e))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.8.3 to 0.9.0
    * launchdarkly-cpp-common bumped from 1.8.0 to 1.9.0

## [3.7.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.7.0...launchdarkly-cpp-client-v3.7.1) (2024-10-08)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.5.3 to 0.5.4

## [3.7.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.6.4...launchdarkly-cpp-client-v3.7.0) (2024-10-01)


### Features

* add client-side C binding for fetching data source state ([#442](https://github.com/launchdarkly/cpp-sdks/issues/442)) ([e8ca616](https://github.com/launchdarkly/cpp-sdks/commit/e8ca616001558216f81b72c7f20a162449e8c6b9))


### Bug Fixes

* client init state should not regress when data source interrupted ([#441](https://github.com/launchdarkly/cpp-sdks/issues/441)) ([4a7f1f9](https://github.com/launchdarkly/cpp-sdks/commit/4a7f1f90c9eafc307b50eb1ce125e7728246f19a))
* improve handling of streaming error state changes/logging ([#439](https://github.com/launchdarkly/cpp-sdks/issues/439)) ([04e7e0e](https://github.com/launchdarkly/cpp-sdks/commit/04e7e0ef64b1933a63ad8d071a0a8f95ce666dc8))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.8.2 to 0.8.3
    * launchdarkly-cpp-sse-client bumped from 0.5.2 to 0.5.3

## [3.6.4](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.6.3...launchdarkly-cpp-client-v3.6.4) (2024-09-04)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.8.1 to 0.8.2
    * launchdarkly-cpp-common bumped from 1.7.0 to 1.8.0

## [3.6.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.6.2...launchdarkly-cpp-client-v3.6.3) (2024-07-25)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.5.1 to 0.5.2

## [3.6.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.6.1...launchdarkly-cpp-client-v3.6.2) (2024-07-15)


### Bug Fixes

* more helpful error messages for streaming connection failures ([#419](https://github.com/launchdarkly/cpp-sdks/issues/419)) ([6bd21ba](https://github.com/launchdarkly/cpp-sdks/commit/6bd21ba1eafb5f19275935e1f62f7304d4dc69f5))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.5.0 to 0.5.1

## [3.6.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.6.0...launchdarkly-cpp-client-v3.6.1) (2024-06-11)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.8.0 to 0.8.1

## [3.6.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.5.0...launchdarkly-cpp-client-v3.6.0) (2024-05-30)


### Features

* specify a custom CA file for TLS peer verification ([#409](https://github.com/launchdarkly/cpp-sdks/issues/409)) ([857dd28](https://github.com/launchdarkly/cpp-sdks/commit/857dd2824f725ee837737130321121595d95d67c))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.7.0 to 0.8.0
    * launchdarkly-cpp-common bumped from 1.6.0 to 1.7.0
    * launchdarkly-cpp-sse-client bumped from 0.4.0 to 0.5.0

## [3.5.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.4.3...launchdarkly-cpp-client-v3.5.0) (2024-05-13)


### Features

* add ability to skip TLS peer verification ([#399](https://github.com/launchdarkly/cpp-sdks/issues/399)) ([0422d35](https://github.com/launchdarkly/cpp-sdks/commit/0422d355a9af0af5225e8d60cb853f9d5cf0c35f))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.6.1 to 0.7.0
    * launchdarkly-cpp-common bumped from 1.5.0 to 1.6.0
    * launchdarkly-cpp-sse-client bumped from 0.3.2 to 0.4.0

## [3.4.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.4.2...launchdarkly-cpp-client-v3.4.3) (2024-04-05)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.6.0 to 0.6.1
    * launchdarkly-cpp-sse-client bumped from 0.3.1 to 0.3.2

## [3.4.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.4.1...launchdarkly-cpp-client-v3.4.2) (2024-04-03)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.3.0 to 0.3.1

## [3.4.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.4.0...launchdarkly-cpp-client-v3.4.1) (2024-03-18)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.4 to 0.6.0

## [3.4.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.3.3...launchdarkly-cpp-client-v3.4.0) (2023-12-26)


### Features

* add LDAllFlagsState_Map C binding ([#350](https://github.com/launchdarkly/cpp-sdks/issues/350)) ([2aca898](https://github.com/launchdarkly/cpp-sdks/commit/2aca898074b16cbb34498c289869b7687413df51))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.3 to 0.5.4
    * launchdarkly-cpp-common bumped from 1.4.0 to 1.5.0

## [3.3.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.3.2...launchdarkly-cpp-client-v3.3.3) (2023-12-22)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.2 to 0.5.3
    * launchdarkly-cpp-common bumped from 1.3.0 to 1.4.0

## [3.3.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.3.1...launchdarkly-cpp-client-v3.3.2) (2023-12-21)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.1 to 0.5.2
    * launchdarkly-cpp-common bumped from 1.2.0 to 1.3.0

## [3.3.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.3.0...launchdarkly-cpp-client-v3.3.1) (2023-12-13)

### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.0 to 0.5.1
    * launchdarkly-cpp-common bumped from 1.1.0 to 1.2.0

## [3.3.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.2.3...launchdarkly-cpp-client-v3.3.0) (2023-12-04)


### Features

* server-side data system ([#304](https://github.com/launchdarkly/cpp-sdks/issues/304)) ([9a3737d](https://github.com/launchdarkly/cpp-sdks/commit/9a3737d09b1e1e57e5c7e6d30fb0c92f606d284c))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.4.0 to 0.5.0
    * launchdarkly-cpp-common bumped from 1.0.0 to 1.1.0
    * launchdarkly-cpp-sse-client bumped from 0.2.0 to 0.3.0

## [3.2.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.2.2...launchdarkly-cpp-client-v3.2.3) (2023-12-04)


### Bug Fixes

* remove Boost::disable_autolinking from client and server linking ([#316](https://github.com/launchdarkly/cpp-sdks/issues/316)) ([e84c6a0](https://github.com/launchdarkly/cpp-sdks/commit/e84c6a071553b128436e6dd1bb664f0fd752e4d1))

## [3.2.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.2.0...launchdarkly-cpp-client-v3.2.1) (2023-10-23)


### Bug Fixes

* allow for installing only the client or server SDK independently ([#269](https://github.com/launchdarkly/cpp-sdks/issues/269)) ([fe08c3c](https://github.com/launchdarkly/cpp-sdks/commit/fe08c3c14600c712ba6480f671fc306eca320044))

## [3.2.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.1.1...launchdarkly-cpp-client-v3.2.0) (2023-10-23)


### Features

* server-side SDK  ([#160](https://github.com/launchdarkly/cpp-sdks/issues/160)) ([75eece3](https://github.com/launchdarkly/cpp-sdks/commit/75eece3a46870fdb6bf4384c112700558099c4d1))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.2.0 to 0.3.0
    * launchdarkly-cpp-common bumped from 0.4.0 to 0.5.0

## [3.1.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.1.0...launchdarkly-cpp-client-v3.1.1) (2023-10-19)


### Bug Fixes

* LD_BUILD_SHARED_LIBS build flag usage ([#260](https://github.com/launchdarkly/cpp-sdks/issues/260)) ([8dd473f](https://github.com/launchdarkly/cpp-sdks/commit/8dd473f825d4d05f1bc4f94621f7e4a4fefab929))

## [3.1.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.10...launchdarkly-cpp-client-v3.1.0) (2023-10-13)


### Features

* clean up LD CMake variables & allow for OpenSSL dynamic link ([#255](https://github.com/launchdarkly/cpp-sdks/issues/255)) ([ed23c9a](https://github.com/launchdarkly/cpp-sdks/commit/ed23c9a347665529a09d18111bb9d3b699381728))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.11 to 0.2.0
    * launchdarkly-cpp-common bumped from 0.3.7 to 0.4.0
    * launchdarkly-cpp-sse-client bumped from 0.1.3 to 0.2.0

## [3.0.10](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.9...launchdarkly-cpp-client-v3.0.10) (2023-10-11)


### Bug Fixes

* treat warnings as errors in CI ([#253](https://github.com/launchdarkly/cpp-sdks/issues/253)) ([7f4f168](https://github.com/launchdarkly/cpp-sdks/commit/7f4f168f47619d7fa8b8952feade485261c69049))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.10 to 0.1.11
    * launchdarkly-cpp-common bumped from 0.3.6 to 0.3.7

## [3.0.8](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.7...launchdarkly-cpp-client-v3.0.8) (2023-09-13)


### Bug Fixes

* stream connections longer than 5 minutes are dropped  ([#244](https://github.com/launchdarkly/cpp-sdks/issues/244)) ([e12664f](https://github.com/launchdarkly/cpp-sdks/commit/e12664f830c84c17242fe9f032d570796555f3d1))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.8 to 0.1.9
    * launchdarkly-cpp-common bumped from 0.3.5 to 0.3.6
    * launchdarkly-cpp-sse-client bumped from 0.1.2 to 0.1.3

## [3.0.7](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.6...launchdarkly-cpp-client-v3.0.7) (2023-08-31)


### Bug Fixes

* allow for specification of initial reconnect delay in streaming data source ([#229](https://github.com/launchdarkly/cpp-sdks/issues/229)) ([d1dde79](https://github.com/launchdarkly/cpp-sdks/commit/d1dde79fde80cc32e19cf384140e138ce64ca02b))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.7 to 0.1.8
    * launchdarkly-cpp-common bumped from 0.3.4 to 0.3.5

## [3.0.6](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.5...launchdarkly-cpp-client-v3.0.6) (2023-08-29)


### Bug Fixes

* LDDataSourceStatusListener_Init should take pointer ([#222](https://github.com/launchdarkly/cpp-sdks/issues/222)) ([0aa3d14](https://github.com/launchdarkly/cpp-sdks/commit/0aa3d1442cbfea3cc32d2ec981590137f0284a46))

## [3.0.5](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.4...launchdarkly-cpp-client-v3.0.5) (2023-08-28)


### Bug Fixes

* initialization of LDFlagListener  ([#218](https://github.com/launchdarkly/cpp-sdks/issues/218)) ([6c263dd](https://github.com/launchdarkly/cpp-sdks/commit/6c263dd9110e4da188a56cabc54f783190e1114c))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.6 to 0.1.7
    * launchdarkly-cpp-common bumped from 0.3.3 to 0.3.4

## [3.0.4](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.3...launchdarkly-cpp-client-v3.0.4) (2023-08-16)

### Bug Fixes
Fixes required to run with msvc 14.1 (vs2017) (https://github.com/launchdarkly/cpp-sdks/issues/195) ([d16b2ea](https://github.com/launchdarkly/cpp-sdks/commit/d16b2ea1131b2a99efcec99b96c90b9384c33dc7))

### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.5 to 0.1.6
    * launchdarkly-cpp-common bumped from 0.3.2 to 0.3.3

## [3.0.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.2...launchdarkly-cpp-client-v3.0.3) (2023-07-14)


### Bug Fixes

* Use correctly calculated polling delay instead of base interval. ([#178](https://github.com/launchdarkly/cpp-sdks/issues/178)) ([8f70f71](https://github.com/launchdarkly/cpp-sdks/commit/8f70f71a893f5a341380691d4896daf43bca271d))

## [3.0.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.1...launchdarkly-cpp-client-v3.0.2) (2023-06-30)


### Bug Fixes

* Fix compilation with boost 1.82. ([#157](https://github.com/launchdarkly/cpp-sdks/issues/157)) ([868e9a6](https://github.com/launchdarkly/cpp-sdks/commit/868e9a647487fa78b3316d2d8f6b2c6728903b48))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.4 to 0.1.5
    * launchdarkly-cpp-common bumped from 0.3.1 to 0.3.2

## [3.0.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v3.0.0...launchdarkly-cpp-client-v3.0.1) (2023-06-08)


### Bug Fixes

* enforce minimum polling interval of 5 minutes ([#144](https://github.com/launchdarkly/cpp-sdks/issues/144)) ([2d60197](https://github.com/launchdarkly/cpp-sdks/commit/2d60197a72624b40088c0cac22d2dda0f30dd7ac))
* ensure x-launchdarkly-tags is sent in event requests ([#145](https://github.com/launchdarkly/cpp-sdks/issues/145)) ([c8b3aee](https://github.com/launchdarkly/cpp-sdks/commit/c8b3aee72b1ca3d33a7f614822c23f2fee6a093a))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.3 to 0.1.4
    * launchdarkly-cpp-common bumped from 0.3.0 to 0.3.1

## [3.0.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v0.2.0...launchdarkly-cpp-client-v3.0.0) (2023-06-01)


### Features

* 3.0.0 Client Release ([19cebd9](https://github.com/launchdarkly/cpp-sdks/commit/19cebd9a06fe515986d8199d45c009856ffd06de))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.2 to 0.1.3
    * launchdarkly-cpp-common bumped from 0.2.0 to 0.3.0

## [0.2.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-client-v0.1.0...launchdarkly-cpp-client-v0.2.0) (2023-05-31)


### Features

* add AllFlags C binding ([#128](https://github.com/launchdarkly/cpp-sdks/issues/128)) ([9aa0794](https://github.com/launchdarkly/cpp-sdks/commit/9aa07941c1c9d4184f8ff009fccb03db785320c3))
* Add C bindings for data source status. ([#124](https://github.com/launchdarkly/cpp-sdks/issues/124)) ([d175abb](https://github.com/launchdarkly/cpp-sdks/commit/d175abb26fdcdf28700315cdd7347dd1399cbe17))
* Add c bindings for FlagNotifier. ([#119](https://github.com/launchdarkly/cpp-sdks/issues/119)) ([11a7f61](https://github.com/launchdarkly/cpp-sdks/commit/11a7f61d56deb1ee10e73fad134efdb05887f86f))
* add Version method to obtain SDK version ([#122](https://github.com/launchdarkly/cpp-sdks/issues/122)) ([1003117](https://github.com/launchdarkly/cpp-sdks/commit/10031170b30f75fa7d182aab51a36ada5e126250))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.1.1 to 0.1.2

## 0.1.0 (2023-05-24)

This is a prerelease version and is not considered suitable for production.

### Features

* add C bindings for Client type ([#92](https://github.com/launchdarkly/cpp-sdks/issues/92)) ([d2852e7](https://github.com/launchdarkly/cpp-sdks/commit/d2852e72708da72c90e949de8cfcb6f36ee78a23))
* Add client support for streaming. ([#25](https://github.com/launchdarkly/cpp-sdks/issues/25)) ([0e3c1f2](https://github.com/launchdarkly/cpp-sdks/commit/0e3c1f21dc1bf76451284e4e7f7f61cf1c503eb6))
* add StartAsync ([#110](https://github.com/launchdarkly/cpp-sdks/issues/110)) ([a5b19ed](https://github.com/launchdarkly/cpp-sdks/commit/a5b19edbc1690ce8b897a161d982391ff52785b4))
* Add support for basic offline mode. ([#94](https://github.com/launchdarkly/cpp-sdks/issues/94)) ([6f968ed](https://github.com/launchdarkly/cpp-sdks/commit/6f968ede4619cef2263e8bfb23b4e33055952f05))
* Add support for logging configuration. ([#88](https://github.com/launchdarkly/cpp-sdks/issues/88)) ([6516711](https://github.com/launchdarkly/cpp-sdks/commit/651671100570a46135ed37219e2b6b55e2311b42))
* Add support for redirection requests. ([#31](https://github.com/launchdarkly/cpp-sdks/issues/31)) ([ba5c5ae](https://github.com/launchdarkly/cpp-sdks/commit/ba5c5aebe45b5e6bab4fff9b859d83ad2bb58afa))
* Add the ability to persist and restore flag configuration. ([#93](https://github.com/launchdarkly/cpp-sdks/issues/93)) ([c50e0d1](https://github.com/launchdarkly/cpp-sdks/commit/c50e0d15da0c449caade91df33c2a125298904cf))
* Ensure correct shared library exports and build configuration. ([#105](https://github.com/launchdarkly/cpp-sdks/issues/105)) ([75070a6](https://github.com/launchdarkly/cpp-sdks/commit/75070a6db8b2ec5f2103513f9efc8003a26b0079))
* eventsource client ([#1](https://github.com/launchdarkly/cpp-sdks/issues/1)) ([ab2b0fe](https://github.com/launchdarkly/cpp-sdks/commit/ab2b0feb50ef9f607d19c29ed2dd648f3c47b472))
* generate analytic events from evaluations ([#36](https://github.com/launchdarkly/cpp-sdks/issues/36)) ([c62dcf6](https://github.com/launchdarkly/cpp-sdks/commit/c62dcf69673ef2fcae2dc2f2d143cf0b0f15d076))
* implement Client type ([#21](https://github.com/launchdarkly/cpp-sdks/issues/21)) ([10265fd](https://github.com/launchdarkly/cpp-sdks/commit/10265fda24191172145f0f22e9f82321f2e3dc6b))
* implement event delivery  ([#29](https://github.com/launchdarkly/cpp-sdks/issues/29)) ([4de5eaa](https://github.com/launchdarkly/cpp-sdks/commit/4de5eaaccba0556c4990dceb501277472bab4385))
* Implement flag manager. ([#20](https://github.com/launchdarkly/cpp-sdks/issues/20)) ([15199f1](https://github.com/launchdarkly/cpp-sdks/commit/15199f111f30b06b99f4ce642d1a614d46b629d1))
* Implement http/https requests. ([#27](https://github.com/launchdarkly/cpp-sdks/issues/27)) ([853d3ff](https://github.com/launchdarkly/cpp-sdks/commit/853d3ff5a4148a9d3ed933d2a23dc8609c75d36b))
* implement Identify method ([#89](https://github.com/launchdarkly/cpp-sdks/issues/89)) ([6ab8e82](https://github.com/launchdarkly/cpp-sdks/commit/6ab8e82522ae9eadb4a6c0db60b4d867da34c472))
* Implement polling data source. ([#28](https://github.com/launchdarkly/cpp-sdks/issues/28)) ([7ef503b](https://github.com/launchdarkly/cpp-sdks/commit/7ef503bdcafcf203e63f8faf8431f0baf019c2ee))
* Implement streaming data source. ([#17](https://github.com/launchdarkly/cpp-sdks/issues/17)) ([9931b96](https://github.com/launchdarkly/cpp-sdks/commit/9931b96f73847d5a1b4456fd4f463d43dade5c1b))
* Include version in user-agent. ([#98](https://github.com/launchdarkly/cpp-sdks/issues/98)) ([a33daac](https://github.com/launchdarkly/cpp-sdks/commit/a33daac78b5e64c3419a4a97bf29b638b679784c))
* make EvaluationReason use enums for Kind and ErrorKind ([#40](https://github.com/launchdarkly/cpp-sdks/issues/40)) ([c330bb8](https://github.com/launchdarkly/cpp-sdks/commit/c330bb89907932bb4b8076a52be60756f84810a8))
* minimal SDK contract tests ([#52](https://github.com/launchdarkly/cpp-sdks/issues/52)) ([5bcf735](https://github.com/launchdarkly/cpp-sdks/commit/5bcf7359471ed71bba353d6bfdfc0205e83d8313))
* Reorganize code to better facilitate encapsulation. ([#87](https://github.com/launchdarkly/cpp-sdks/issues/87)) ([94f94ae](https://github.com/launchdarkly/cpp-sdks/commit/94f94aee4b8961a3001afd39f936e9c744fd9759))
* replace Encrypted/Plain clients with foxy library ([#39](https://github.com/launchdarkly/cpp-sdks/issues/39)) ([33e92df](https://github.com/launchdarkly/cpp-sdks/commit/33e92df2e970c607bead4a912fc737027750c8fb))
* Support flag change notifications. ([#41](https://github.com/launchdarkly/cpp-sdks/issues/41)) ([24c6cd8](https://github.com/launchdarkly/cpp-sdks/commit/24c6cd81cea678bdb6930600a919b1bc5a698c88))
* Support handling invalid URLs for asio requests. ([#30](https://github.com/launchdarkly/cpp-sdks/issues/30)) ([64b8aaf](https://github.com/launchdarkly/cpp-sdks/commit/64b8aafdbac07fbf2a82f1bb9fde762c63fd79e7))
* Update windows static builds. ([#103](https://github.com/launchdarkly/cpp-sdks/issues/103)) ([5d08380](https://github.com/launchdarkly/cpp-sdks/commit/5d0838099f7a99de49a604a9b5133325959705ff))
* Use object libraries. ([#99](https://github.com/launchdarkly/cpp-sdks/issues/99)) ([1d848e5](https://github.com/launchdarkly/cpp-sdks/commit/1d848e552def961a0468bfb6bab33cb1c4a86d3b))


### Bug Fixes

* include application tags in streaming/polling requests ([#96](https://github.com/launchdarkly/cpp-sdks/issues/96)) ([76647b1](https://github.com/launchdarkly/cpp-sdks/commit/76647b102d2800e7ca866b872d713cf2c3aea28b))
* make passing of LD_NONBLOCKING in C bindings consistent ([#107](https://github.com/launchdarkly/cpp-sdks/issues/107)) ([36f56b5](https://github.com/launchdarkly/cpp-sdks/commit/36f56b5057b465c2afffc212f078ffcd55d33757))
* remove extra call to data_source-&gt;Start() in api.cpp ([#37](https://github.com/launchdarkly/cpp-sdks/issues/37)) ([33458a4](https://github.com/launchdarkly/cpp-sdks/commit/33458a4f6f7558cca6c4bce721b3d70be5d524f5))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.0.0 to 0.1.0
    * launchdarkly-cpp-common bumped from 0.0.0 to 0.1.0
