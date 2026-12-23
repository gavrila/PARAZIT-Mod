#!/usr/bin/env bash
set -euo pipefail

# GitHub-hosted Ubuntu runners default to azure.archive.ubuntu.com, which can
# stall during large dependency downloads. Prefer the official Ubuntu archive
# while retaining the rest of each configured source file.
if [ "$(id -u)" -eq 0 ]; then
  SUDO=()
else
  SUDO=(sudo)
fi

for source in /etc/apt/sources.list /etc/apt/sources.list.d/*.list /etc/apt/sources.list.d/*.sources; do
  [ -f "$source" ] || continue
  "${SUDO[@]}" sed -i \
    -e 's|security\.azure\.archive\.ubuntu\.com|security.ubuntu.com|g' \
    -e 's|azure\.archive\.ubuntu\.com|archive.ubuntu.com|g' \
    "$source"
done

# Give every APT invocation bounded connection timeouts and retries so a
# temporary mirror stall does not fail the job immediately.
cat <<'EOF' | "${SUDO[@]}" tee /etc/apt/apt.conf.d/80parazit-ci >/dev/null
Acquire::Retries "5";
Acquire::http::Timeout "30";
Acquire::https::Timeout "30";
EOF
