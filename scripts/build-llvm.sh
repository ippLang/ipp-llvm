#!/usr/bin/env bash
# Configures, builds and installs LLVM for ipp-llvm.
#
# Runs inside CLion's Flatpak sandbox so that LLVM is built with the same GCC
# that CLion uses (see README.md, section "LLVM build"). Call it from the host:
#
#   scripts/build-llvm.sh
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"   # CompilerDevelopment/

if [[ -z "${FLATPAK_ID:-}" ]]; then
  exec flatpak run --command=bash com.jetbrains.CLion "$(realpath "${BASH_SOURCE[0]}")" "$@"
fi

echo "== $(gcc --version | head -1), $(cmake --version | head -1)"

cmake -S "$ROOT/llvm-project/llvm" -B "$ROOT/llvm-build" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DLLVM_ENABLE_ASSERTIONS=ON \
  -DLLVM_ENABLE_PROJECTS="lld" \
  -DLLVM_TARGETS_TO_BUILD="X86" \
  -DCMAKE_INSTALL_PREFIX="$ROOT/llvm-install" \
  -DLLVM_PARALLEL_LINK_JOBS=4 \
  -DLLVM_INCLUDE_BENCHMARKS=OFF \
  -DLLVM_INCLUDE_EXAMPLES=OFF \
  -DLLVM_ENABLE_ZLIB=OFF \
  -DLLVM_ENABLE_ZSTD=OFF \
  -DLLVM_ENABLE_LIBXML2=OFF \
  -DLLVM_ENABLE_LIBEDIT=OFF \
  -DLLVM_INSTALL_GTEST=ON

cmake --build "$ROOT/llvm-build"
cmake --install "$ROOT/llvm-build"
echo "== installed to $ROOT/llvm-install"
