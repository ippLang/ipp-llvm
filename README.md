# ipp-llvm

A compiler for the language i++ built on LLVM, written in C++.

This project is separate from the Java reference compiler (`CompilerInfrastructure`). The two share only the
language specification, not the implementation.

## Language specification

The specification is binding for this compiler. It lives in the repository of the Java reference compiler,
branch `ipp-reference`:

[`ippLang/CompilerInfrastructure`: `src/main/java/org/example/compiler/frontend/ipp/ipp-Specification.md`](https://github.com/ippLang/CompilerInfrastructure/blob/ipp-reference/src/main/java/org/example/compiler/frontend/ipp/ipp-Specification.md)

It is not copied into this project, so there is only one version of it.

## Folder layout

    CompilerDevelopment/
      llvm-project/    LLVM source (git, branch main)
      llvm-build/      LLVM build folder (Ninja)
      llvm-install/    installed LLVM (headers, libraries, CMake files, tools such as llc, opt, ld.lld)
      ipp-llvm/        this project

## LLVM build

LLVM is built with the GCC of CLion's Flatpak sandbox (Freedesktop SDK). Its libstdc++ is the oldest one on this
machine, so the libraries link both in CLion and on the host (newer GCC).

Configuration: projects `llvm;lld`, target `X86` (covers Windows and Linux x86-64), `Release` with assertions.
The exact commands are in `scripts/build-llvm.sh`.

## Build and test this project

In CLion: open the folder. CLion shows the presets `debug` and `release` from `CMakePresets.json` as CMake
profiles; its own default profile works as well, because `CMakeLists.txt` falls back to `../llvm-install`.
The tests appear as the run configuration *All CTest*.

In a terminal:

    cmake --preset debug
    cmake --build --preset debug
    ctest --preset debug

## Current state

`src/main.cpp` is only an environment smoke test: it creates the LLVM IR for a `main` that returns 42 and writes an
object file. It is not the i++ compiler yet.

There are two CTest tests (`cmake/smoke-test.cmake`); each passes when the program returns 42:

- `smoke-linux`: `ippc` writes `smoke.o`, the C++ compiler links it, the program runs.
- `smoke-windows`: `ippc` writes `smoke.obj` for `x86_64-pc-windows-msvc`, `lld-link` from the LLVM build links it
  into `smoke.exe`, Wine runs it. Inside CLion's Flatpak sandbox Wine is started on the host with
  `flatpak-spawn --host`. Without Wine the test is not registered (CMake prints a message).

By hand:

    build/debug/ippc build/smoke.o
    cc build/smoke.o -o build/smoke && build/smoke; echo $?     # prints 42
