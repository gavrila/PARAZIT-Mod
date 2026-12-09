# Contributing to PARAZIT-Mod

Base changes on the current target branch. Describe the behavior you are changing and any compatibility impact on existing servers, clients, or player data.

- Use native C or C++ for core features and reuse existing game and administration systems.
- Document public commands and cvars, including defaults, ranges, and upgrade steps.
- Add an English changelog entry under the applicable version.
- Include automated tests for behavior that can be tested independently. For gameplay changes, provide reproducible client and dedicated-server test steps and results.
- Check the documentation and packaging workflows. Keep build output, local logs, player databases, and private configuration out of commits.

See the [build guide](docs/BUILD.md) and [server setup guide](docs/SERVER_SETUP.md).
