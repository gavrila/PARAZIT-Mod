#!/usr/bin/env bash
# Run after the Linux x64 release build, from the repository root.
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
build=build.linux64-release
mapfile -t objects < <(find "$build/ui" -name '*.o')
g++ -std=gnu++17 -fno-exceptions -fno-rtti -Wno-write-strings -UNDEBUG \
    -DPARAZIT_LINUX64 -DUIDLL -Isrc -Isrc/sqlite3 -Isrc/jsoncpp -I"$build" -Ipak \
    tests/parazit_keys_test.cpp "${objects[@]}" "$build"/{base/libbase,jsoncpp/libjsoncpp}.a \
    -ldl -lm -lpthread -o "$work/keys"
"$work/keys" | sort > "$work/reset"
sed -n 's/^bind [^ ]* "\(.*\)".*/\1/p' parazit/parazit-bind.cfg | sort > "$work/profile"
diff -u "$work/profile" "$work/reset"
