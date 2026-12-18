#!/usr/bin/env bash
# Build the ARM64 module on native AArch64 Linux. No firmware or network required.
set -euo pipefail
cd "$(dirname "$0")"
[[ $(uname -sm) == 'Linux aarch64' ]] || { echo 'Use an ARM64 Linux build environment.' >&2; exit 1; }
cmake -S . -B build/native -G Ninja -DCMAKE_BUILD_TYPE=Release -DMPC_VST="$PWD/third_party"
cmake --build build/native --target osirus_bank_test -j "${JOBS:-4}"
build/native/osirus_bank_test
g++ -std=c++17 tests/jit_cache_test.cpp -o build/jit-test
build/jit-test
mapfile -t libs < <(find build/native -name '*.a' -print)
cxx=(-std=c++17 -O2 -mcpu=cortex-a76 -Ithird_party/sdk/framework -Ithird_party/wrapper -Isrc
     '-DOSIRUS_NAME="Osirus 1024 P4"' -DOSIRUS_UID=79,115,80,52)
link=(-Wl,--start-group "${libs[@]}" -Wl,--end-group -ldl -lpthread -lm)
g++ "${cxx[@]}" -fPIC -shared -fvisibility=hidden -fvisibility-inlines-hidden -fno-gnu-unique \
  -ffunction-sections -fdata-sections -o build/osirus.so src/OsirusPlugin.cpp \
  -Wl,--gc-sections -Wl,--version-script=third_party/sdk/exports.map -Wl,--exclude-libs,ALL \
  -static-libstdc++ -static-libgcc "${link[@]}"
strip --strip-unneeded build/osirus.so
nm -D --defined-only build/osirus.so
if [[ ${1:-} == --host-test ]]; then
  g++ "${cxx[@]}" -DOSIRUS_TEST '-DOSIRUS_EXPECT_NAME="Osirus 1024 P4"' tests/host_test.cpp src/OsirusPlugin.cpp "${link[@]}" -o build/host-test
fi
