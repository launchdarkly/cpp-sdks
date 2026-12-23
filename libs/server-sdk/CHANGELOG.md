# Changelog

## [3.15.4](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.15.3...launchdarkly-cpp-server-v3.15.4) (2026-12-23)


### Bug Fixes

* Don't engage the FDv1 fallback when no FDv2 synchronizer is configured ([#680](https://github.com/launchdarkly/cpp-sdks/issues/680)) ([abb4e7a](https://github.com/launchdarkly/cpp-sdks/commit/abb4e7a5c77362d1a6357fe5a31128f65f3a2e58))
* Drop Track calls with a NaN or infinite metric value ([#664](https://github.com/launchdarkly/cpp-sdks/issues/664)) ([64239d9](https://github.com/launchdarkly/cpp-sdks/commit/64239d94753558422e98b9d76c40563961773cbd))
* Ignore a stream delete for an unknown kind of item instead of restarting the stream ([#657](https://github.com/launchdarkly/cpp-sdks/issues/657)) ([875f9f2](https://github.com/launchdarkly/cpp-sdks/commit/875f9f299dc40ae7def47d1aaa2ca9ec4552e936))
* Keep polling for flag updates after the first poll response ([#646](https://github.com/launchdarkly/cpp-sdks/issues/646)) ([5f67e0c](https://github.com/launchdarkly/cpp-sdks/commit/5f67e0ce09c5eaa9e77bfc974e0357caab79c2b4))
* Prevent polling from keeping a stale ETag after a response without one ([#665](https://github.com/launchdarkly/cpp-sdks/issues/665)) ([330b090](https://github.com/launchdarkly/cpp-sdks/commit/330b0909d5d0a0787da21c558e8d0cfb0e20f3ae))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.16.2 to 0.16.3
    * @launchdarkly/cpp-sse-client bumped from 0.8.0 to 0.8.1

## [3.15.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.15.2...launchdarkly-cpp-server-v3.15.3) (2026-11-18)


### Bug Fixes

* Clear selectorless FDv2 state in client and server SDKs ([#640](https://github.com/launchdarkly/cpp-sdks/issues/640)) ([6d755d9](https://github.com/launchdarkly/cpp-sdks/commit/6d755d9160bfe2d3a299cf8c442d6516758fed54))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.16.1 to 0.16.2

## [3.15.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.15.1...launchdarkly-cpp-server-v3.15.2) (2026-11-18)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.16.0 to 0.16.1

## [3.15.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.15.0...launchdarkly-cpp-server-v3.15.1) (2026-11-17)


### Bug Fixes

* Default the FDv1 fallback to polling, and stop synthesizing one in contract tests ([#641](https://github.com/launchdarkly/cpp-sdks/issues/641)) ([8df0d7d](https://github.com/launchdarkly/cpp-sdks/commit/8df0d7d541cba8c5eecbd1c608bf206122162c90))
* Record the default value in analytics events when a typed evaluation has the wrong type ([#643](https://github.com/launchdarkly/cpp-sdks/issues/643)) ([6b08881](https://github.com/launchdarkly/cpp-sdks/commit/6b08881278099495b3e6972cfdf7ed99cdca4193))

## [3.15.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.14.0...launchdarkly-cpp-server-v3.15.0) (2026-11-04)


### Features

* Add the FDv2 data source orchestrator to the client SDK ([#612](https://github.com/launchdarkly/cpp-sdks/issues/612)) ([7633334](https://github.com/launchdarkly/cpp-sdks/commit/7633334e8e7e9d01e9d573890c0bf6b9c06cd880))


### Bug Fixes

* Prevent the C API from swapping track data and metric values ([#639](https://github.com/launchdarkly/cpp-sdks/issues/639)) ([b363019](https://github.com/launchdarkly/cpp-sdks/commit/b3630194b995357b85bf94285213b87a7d164f63))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.15.0 to 0.16.0

## [3.14.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.13.1...launchdarkly-cpp-server-v3.14.0) (2026-09-24)


### Features

* Add the FDv2 streaming synchronizer to the client SDK ([#611](https://github.com/launchdarkly/cpp-sdks/issues/611)) ([edf0e4f](https://github.com/launchdarkly/cpp-sdks/commit/edf0e4f68af8095e2102b3419ebad06824034970))


### Bug Fixes

* allow lazy load evaluations when $inited key is not set ([#508](https://github.com/launchdarkly/cpp-sdks/issues/508)) ([120b79a](https://github.com/launchdarkly/cpp-sdks/commit/120b79aa0fe52a28477035702f23fbc2dc95df12))
* Read keyed tombstones as deleted, not as live items ([#615](https://github.com/launchdarkly/cpp-sdks/issues/615)) ([c2d54e1](https://github.com/launchdarkly/cpp-sdks/commit/c2d54e18598c240ad8c8def1dbcc0835bd5e2b45))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.14.2 to 0.15.0
    * @launchdarkly/cpp-sse-client bumped from 0.7.1 to 0.8.0

## [3.13.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.13.0...launchdarkly-cpp-server-v3.13.1) (2026-08-04)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.14.1 to 0.14.2
    * @launchdarkly/cpp-sse-client bumped from 0.7.0 to 0.7.1

## [3.13.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.12.0...launchdarkly-cpp-server-v3.13.0) (2026-07-24)


### Features

* Add C bindings for Big Segments ([#573](https://github.com/launchdarkly/cpp-sdks/issues/573)) ([948878e](https://github.com/launchdarkly/cpp-sdks/commit/948878e376d2d4984775282bf32e4473ea976785))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.14.0 to 0.14.1

## [3.12.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.11.0...launchdarkly-cpp-server-v3.12.0) (2026-07-01)


### Features

* Add C bindings for FDv2 data system ([#572](https://github.com/launchdarkly/cpp-sdks/issues/572)) ([c8af14d](https://github.com/launchdarkly/cpp-sdks/commit/c8af14d9cc7760dc941c70a08c36c3f79048273b))

## [3.11.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.10.1...launchdarkly-cpp-server-v3.11.0) (2026-06-29)


### Features

* add FDv1AdapterSynchronizer wrapping IDataSynchronizer as IFDv2Synchronizer ([#540](https://github.com/launchdarkly/cpp-sdks/issues/540)) ([d6368b8](https://github.com/launchdarkly/cpp-sdks/commit/d6368b81c6e336e830564d2cb1d00d00d4b89786))
* add FDv2 configuration builder ([#545](https://github.com/launchdarkly/cpp-sdks/issues/545)) ([43850ce](https://github.com/launchdarkly/cpp-sdks/commit/43850ce06767d16c8cd4a7274bcbcc6920e5b50e))
* add IBigSegmentStore interface + Redis and DynamoDB stores ([#536](https://github.com/launchdarkly/cpp-sdks/issues/536)) ([136aca7](https://github.com/launchdarkly/cpp-sdks/commit/136aca7ea0bc1a057db0bd7aac7838d2bc838d74))
* add internal BigSegmentsBuilder + config struct ([#541](https://github.com/launchdarkly/cpp-sdks/issues/541)) ([3c88c2a](https://github.com/launchdarkly/cpp-sdks/commit/3c88c2a7a1f4262ecbdf36b7039bffcbf452738a))
* add internal BigSegmentStoreWrapper with caching and status polling ([#543](https://github.com/launchdarkly/cpp-sdks/issues/543)) ([47fa5c2](https://github.com/launchdarkly/cpp-sdks/commit/47fa5c25054372fa3fca2b2149a0695866316e87))
* add server FDv2 data system orchestrator ([#529](https://github.com/launchdarkly/cpp-sdks/issues/529)) ([65e110f](https://github.com/launchdarkly/cpp-sdks/commit/65e110fe118aa9f291c68a7d2e63435797ddcf73))
* add X-LaunchDarkly-Instance-Id header to server SDK (SDK-2353) ([#532](https://github.com/launchdarkly/cpp-sdks/issues/532)) ([fd0c761](https://github.com/launchdarkly/cpp-sdks/commit/fd0c76194542be654aa21b45c8aac3e84418b3ff))
* evaluate big segments ([#550](https://github.com/launchdarkly/cpp-sdks/issues/550)) ([505ee46](https://github.com/launchdarkly/cpp-sdks/commit/505ee4668bd428394e27ff85e6e7ec998a76abe2))
* expose Big Segments via public Client and Config APIs ([#552](https://github.com/launchdarkly/cpp-sdks/issues/552)) ([c5fd239](https://github.com/launchdarkly/cpp-sdks/commit/c5fd23900c461e342fd4c2813c466565e799392a))
* orchestrator switches to FDv1 fallback on directive ([#539](https://github.com/launchdarkly/cpp-sdks/issues/539)) ([44f2522](https://github.com/launchdarkly/cpp-sdks/commit/44f2522d56227fd4d2d0b8f84592c5ef8e51a532))
* propagate FDv1 fallback directive from FDv2 polling and streaming sources ([#538](https://github.com/launchdarkly/cpp-sdks/issues/538)) ([edd96fe](https://github.com/launchdarkly/cpp-sdks/commit/edd96fe54a18286b5066db040fed4a2135da240f))


### Bug Fixes

* FDv2 fixes surfaced by v3 contract test harness ([#547](https://github.com/launchdarkly/cpp-sdks/issues/547)) ([e9c3c04](https://github.com/launchdarkly/cpp-sdks/commit/e9c3c04f83a5d16520c4790afa540262a17614cf))
* stop accumulating WhenAny continuations on the Conditions aggregate ([#562](https://github.com/launchdarkly/cpp-sdks/issues/562)) ([5f8bf79](https://github.com/launchdarkly/cpp-sdks/commit/5f8bf79a12b49af0ace147088fe0b14c113bc052))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * @launchdarkly/cpp-internal bumped from 0.13.0 to 0.14.0
    * @launchdarkly/cpp-common bumped from 1.11.0 to 1.12.0
    * @launchdarkly/cpp-sse-client bumped from 0.6.1 to 0.7.0

## [3.10.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.10.0...launchdarkly-cpp-server-v3.10.1) (2025-11-12)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.6.0 to 0.6.1

## [3.10.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.9.1...launchdarkly-cpp-server-v3.10.0) (2025-11-03)


### Features

* Add proxy support when using CURL networking. ([c9a6b17](https://github.com/launchdarkly/cpp-sdks/commit/c9a6b17aa7673c7b2b5f984b3e7027153ab1d16c))
* Add support for CURL networking. ([c9a6b17](https://github.com/launchdarkly/cpp-sdks/commit/c9a6b17aa7673c7b2b5f984b3e7027153ab1d16c))
* Add support for hooks. ([03e2a59](https://github.com/launchdarkly/cpp-sdks/commit/03e2a59bc6b39fbc390b12f8041fd63a9993df66))


### Bug Fixes

* Discard track events when the associated context is invalid. ([03e2a59](https://github.com/launchdarkly/cpp-sdks/commit/03e2a59bc6b39fbc390b12f8041fd63a9993df66))
* Handle null payloads. ([#497](https://github.com/launchdarkly/cpp-sdks/issues/497)) ([d12b7a0](https://github.com/launchdarkly/cpp-sdks/commit/d12b7a00b8055ba5aabc8179d7d459d4d28db32f))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.12.1 to 0.13.0
    * launchdarkly-cpp-common bumped from 1.10.0 to 1.11.0
    * launchdarkly-cpp-sse-client bumped from 0.5.5 to 0.6.0

## [3.9.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.9.0...launchdarkly-cpp-server-v3.9.1) (2025-10-10)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.12.0 to 0.12.1

## [3.9.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.8.2...launchdarkly-cpp-server-v3.9.0) (2025-06-04)


### Features

* Inline context for custom events ([#477](https://github.com/launchdarkly/cpp-sdks/issues/477)) ([6a96b13](https://github.com/launchdarkly/cpp-sdks/commit/6a96b135a2a02535c767de44b903ea51d905b1a3))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.11.0 to 0.12.0

## [3.8.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.8.1...launchdarkly-cpp-server-v3.8.2) (2025-05-02)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.10.1 to 0.11.0
    * launchdarkly-cpp-common bumped from 1.9.0 to 1.10.0

## [3.8.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.8.0...launchdarkly-cpp-server-v3.8.1) (2025-01-28)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.10.0 to 0.10.1
    * launchdarkly-cpp-sse-client bumped from 0.5.4 to 0.5.5

## [3.8.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.7.0...launchdarkly-cpp-server-v3.8.0) (2024-11-08)


### Features

* expose prerequisite relations in AllFlags API ([#463](https://github.com/launchdarkly/cpp-sdks/issues/463)) ([56de5f5](https://github.com/launchdarkly/cpp-sdks/commit/56de5f5e8b1a9f44dab79544fc2954abb50b8b88))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.9.0 to 0.10.0

## [3.7.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.6.2...launchdarkly-cpp-server-v3.7.0) (2024-10-30)


### Features

* add LDValue_SerializeJSON C binding ([90eb880](https://github.com/launchdarkly/cpp-sdks/commit/90eb880b7b769ba491c9da5734f5db7eda31f15e))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.8.3 to 0.9.0
    * launchdarkly-cpp-common bumped from 1.8.0 to 1.9.0

## [3.6.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.6.1...launchdarkly-cpp-server-v3.6.2) (2024-10-08)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.5.3 to 0.5.4

## [3.6.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.6.0...launchdarkly-cpp-server-v3.6.1) (2024-10-01)


### Bug Fixes

* improve caching behavior of database integration ([#444](https://github.com/launchdarkly/cpp-sdks/issues/444)) ([5f47864](https://github.com/launchdarkly/cpp-sdks/commit/5f4786467888bdb15b10d342e12a1c7fb9094ca6))
* improve handling of streaming error state changes/logging ([#439](https://github.com/launchdarkly/cpp-sdks/issues/439)) ([04e7e0e](https://github.com/launchdarkly/cpp-sdks/commit/04e7e0ef64b1933a63ad8d071a0a8f95ce666dc8))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.8.2 to 0.8.3
    * launchdarkly-cpp-sse-client bumped from 0.5.2 to 0.5.3

## [3.6.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.5.3...launchdarkly-cpp-server-v3.6.0) (2024-09-04)


### Features

* server-side payload filters ([#435](https://github.com/launchdarkly/cpp-sdks/issues/435)) ([aaff0b8](https://github.com/launchdarkly/cpp-sdks/commit/aaff0b82a25e44fa104403f6de65404a51561a56))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.8.1 to 0.8.2
    * launchdarkly-cpp-common bumped from 1.7.0 to 1.8.0

## [3.5.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.5.2...launchdarkly-cpp-server-v3.5.3) (2024-07-25)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.5.1 to 0.5.2

## [3.5.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.5.1...launchdarkly-cpp-server-v3.5.2) (2024-07-15)


### Bug Fixes

* more helpful error messages for streaming connection failures ([#419](https://github.com/launchdarkly/cpp-sdks/issues/419)) ([6bd21ba](https://github.com/launchdarkly/cpp-sdks/commit/6bd21ba1eafb5f19275935e1f62f7304d4dc69f5))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.5.0 to 0.5.1

## [3.5.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.5.0...launchdarkly-cpp-server-v3.5.1) (2024-06-11)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.8.0 to 0.8.1

## [3.5.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.4.0...launchdarkly-cpp-server-v3.5.0) (2024-05-30)


### Features

* specify a custom CA file for TLS peer verification ([#409](https://github.com/launchdarkly/cpp-sdks/issues/409)) ([857dd28](https://github.com/launchdarkly/cpp-sdks/commit/857dd2824f725ee837737130321121595d95d67c))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.7.0 to 0.8.0
    * launchdarkly-cpp-common bumped from 1.6.0 to 1.7.0
    * launchdarkly-cpp-sse-client bumped from 0.4.0 to 0.5.0

## [3.4.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.3.6...launchdarkly-cpp-server-v3.4.0) (2024-05-13)


### Features

* add ability to skip TLS peer verification ([#399](https://github.com/launchdarkly/cpp-sdks/issues/399)) ([0422d35](https://github.com/launchdarkly/cpp-sdks/commit/0422d355a9af0af5225e8d60cb853f9d5cf0c35f))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.6.1 to 0.7.0
    * launchdarkly-cpp-common bumped from 1.5.0 to 1.6.0
    * launchdarkly-cpp-sse-client bumped from 0.3.2 to 0.4.0

## [3.3.6](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.3.5...launchdarkly-cpp-server-v3.3.6) (2024-04-05)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.6.0 to 0.6.1
    * launchdarkly-cpp-sse-client bumped from 0.3.1 to 0.3.2

## [3.3.5](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.3.4...launchdarkly-cpp-server-v3.3.5) (2024-04-04)


### Bug Fixes

* Evaluate should not share EvaluationStack between calls ([#374](https://github.com/launchdarkly/cpp-sdks/issues/374)) ([7fd64ef](https://github.com/launchdarkly/cpp-sdks/commit/7fd64efa028f87306c73fe2fd09ee18683ec24f2))

## [3.3.4](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.3.3...launchdarkly-cpp-server-v3.3.4) (2024-04-03)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-sse-client bumped from 0.3.0 to 0.3.1

## [3.3.3](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.3.2...launchdarkly-cpp-server-v3.3.3) (2024-03-18)


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.4 to 0.6.0

## [3.3.2](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.3.1...launchdarkly-cpp-server-v3.3.2) (2024-02-15)


### Bug Fixes

* server sdk should have CPPServer user agent ([#371](https://github.com/launchdarkly/cpp-sdks/issues/371)) ([b403105](https://github.com/launchdarkly/cpp-sdks/commit/b403105f919e42dfb9664cce805b459bd740a4b3))

## [3.3.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.3.0...launchdarkly-cpp-server-v3.3.1) (2024-01-19)


### Bug Fixes

* add missing &lt;cstdint&gt; in various headers ([#360](https://github.com/launchdarkly/cpp-sdks/issues/360)) ([2d9351c](https://github.com/launchdarkly/cpp-sdks/commit/2d9351c6f584881b7164258785270e5926f4db4c))

## [3.3.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.2.0...launchdarkly-cpp-server-v3.3.0) (2023-12-26)


### Features

* add LDAllFlagsState_Map C binding ([#350](https://github.com/launchdarkly/cpp-sdks/issues/350)) ([2aca898](https://github.com/launchdarkly/cpp-sdks/commit/2aca898074b16cbb34498c289869b7687413df51))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.3 to 0.5.4
    * launchdarkly-cpp-common bumped from 1.4.0 to 1.5.0

## [3.2.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.1.0...launchdarkly-cpp-server-v3.2.0) (2023-12-22)


### Features

* redis data source C bindings ([#345](https://github.com/launchdarkly/cpp-sdks/issues/345)) ([03b7de1](https://github.com/launchdarkly/cpp-sdks/commit/03b7de195febdcd4739d670448f5aefcbc2e9a2d))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.2 to 0.5.3
    * launchdarkly-cpp-common bumped from 1.3.0 to 1.4.0

## [3.1.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.0.1...launchdarkly-cpp-server-v3.1.0) (2023-12-21)


### Features

* add C binding for context keys cache capacity configuration ([#346](https://github.com/launchdarkly/cpp-sdks/issues/346)) ([8793fc4](https://github.com/launchdarkly/cpp-sdks/commit/8793fc446d24fb1fe4999daa2557e5ded2bbecbf))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.1 to 0.5.2
    * launchdarkly-cpp-common bumped from 1.2.0 to 1.3.0

## [3.0.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v3.0.0...launchdarkly-cpp-server-v3.0.1) (2023-12-13)


### Bug Fixes

* double variation was returning ints ([#335](https://github.com/launchdarkly/cpp-sdks/issues/335)) ([ef0559d](https://github.com/launchdarkly/cpp-sdks/commit/ef0559d0bfe4a662cfe558a73afed66a9db9d3b5))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.5.0 to 0.5.1
    * launchdarkly-cpp-common bumped from 1.1.0 to 1.2.0

## [3.0.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v0.3.0...launchdarkly-cpp-server-v3.0.0) (2023-12-04)


### Features

* server sdk 3.0 ([#324](https://github.com/launchdarkly/cpp-sdks/issues/324)) ([fb407d8](https://github.com/launchdarkly/cpp-sdks/commit/fb407d8ad2b681a95799f63896d1c03964026b01))

## [0.3.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v0.2.1...launchdarkly-cpp-server-v0.3.0) (2023-12-04)


### Features

* server-side data system ([#304](https://github.com/launchdarkly/cpp-sdks/issues/304)) ([9a3737d](https://github.com/launchdarkly/cpp-sdks/commit/9a3737d09b1e1e57e5c7e6d30fb0c92f606d284c))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.4.0 to 0.5.0
    * launchdarkly-cpp-common bumped from 1.0.0 to 1.1.0
    * launchdarkly-cpp-sse-client bumped from 0.2.0 to 0.3.0

## [0.2.1](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v0.2.0...launchdarkly-cpp-server-v0.2.1) (2023-12-04)


### Bug Fixes

* remove Boost::disable_autolinking from client and server linking ([#316](https://github.com/launchdarkly/cpp-sdks/issues/316)) ([e84c6a0](https://github.com/launchdarkly/cpp-sdks/commit/e84c6a071553b128436e6dd1bb664f0fd752e4d1))

## [0.2.0](https://github.com/launchdarkly/cpp-sdks/compare/launchdarkly-cpp-server-v0.1.0...launchdarkly-cpp-server-v0.2.0) (2023-11-29)


### ⚠ BREAKING CHANGES

* move server side config into lib/server ([#283](https://github.com/launchdarkly/cpp-sdks/issues/283))

### Code Refactoring

* move server side config into lib/server ([#283](https://github.com/launchdarkly/cpp-sdks/issues/283)) ([c58de8f](https://github.com/launchdarkly/cpp-sdks/commit/c58de8f3914bf83fa8662cccf5b284de3179852d))


### Dependencies

* The following workspace dependencies were updated
  * dependencies
    * launchdarkly-cpp-internal bumped from 0.3.0 to 0.4.0
    * launchdarkly-cpp-common bumped from 0.5.0 to 1.0.0

## 0.1.0 (2023-10-25)


### Features

* server-side SDK  ([#160](https://github.com/launchdarkly/cpp-sdks/issues/160)) ([75eece3](https://github.com/launchdarkly/cpp-sdks/commit/75eece3a46870fdb6bf4384c112700558099c4d1))


### Bug Fixes

* allow for installing only the client or server SDK independently ([#269](https://github.com/launchdarkly/cpp-sdks/issues/269)) ([fe08c3c](https://github.com/launchdarkly/cpp-sdks/commit/fe08c3c14600c712ba6480f671fc306eca320044))
