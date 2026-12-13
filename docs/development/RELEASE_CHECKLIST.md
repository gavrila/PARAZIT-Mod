# Release checklist

- [ ] Complete preceding release gates and verify the feature checklist.
- [ ] Verify runtime compatibility and native platform builds.
- [ ] Check package contents, versions, SHA-256, and clean installation.
- [ ] Validate configuration, documentation and download links.
- [ ] Verify release assets contain no credentials or production data.

### 2.6.0 package names

The release pipeline generates Full, Windows, Linux, macOS, Android,
WebAssembly, Server-Configs and Documentation archives, the unified PK3,
per-platform binaries and SHA256SUMS.txt. The aggregation and archive path
smoke test passed with synthetic modules. Build and verify all archives
with real modules from the exact release commit before publishing.
