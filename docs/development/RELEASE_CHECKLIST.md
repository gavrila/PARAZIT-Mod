# Release checklist

- [ ] Complete preceding release gates and verify the feature checklist.
- [ ] Verify runtime compatibility and native platform builds.
- [ ] Check package contents, versions, SHA-256, and clean installation.
- [ ] Validate configuration, documentation and download links.
- [ ] Verify release assets contain no credentials or production data.

## 2.6.0 package names

The release pipeline generates Full, Windows, Linux, macOS, Android,
WebAssembly, Server-Configs and Documentation archives, the unified PK3,
per-platform binaries and SHA256SUMS.txt. The aggregation and archive path
smoke test passed with synthetic modules. Build and verify all archives
with real modules from the exact release commit before publishing.


## 3.2.2 experimental integration gate

- [ ] Verify current exact-HEAD full Linux, Windows, macOS, Android, WASM and musl build/packaging workflows; inspect artifacts and SHA-256 manifest.
- [ ] Verify menu/profile, crosshair, forcecvar with PRZAC off, TAB spectator team, four camera feeds, colored name/team/class and watched weapon, AC shield authorization in a real client.
- [ ] Exercise each opt-in 3.1.5–3.2.0 feature on an isolated server; check defaults and disable paths. In particular test sandbag collision and tactical ping enemy/spectator exclusion.
- [ ] Follow [Crash recovery](CRASH_RECOVERY.md) and reproduce original ghostCleanup/ghostPrune scenarios with actual Omni-Bot and map/shutdown workflows. Capture exact binaries, server logs and results.
- [ ] Obtain explicit Stable promotion authorization after reviewing runtime evidence. Development workflow does not publish releases or create tags.
