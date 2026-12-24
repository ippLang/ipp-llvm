# ipp-llvm

**Purpose:** overview of the repository, how to build it and how to run the tests.
**Binding force:** descriptive. The language is defined only by the specification; the work rules and the design
are in German in `AGENTS.md` and `docs/` (design `docs/entwurf.md`, work plan `docs/arbeitsplan.md`, questions
`docs/fragen.md`). If this file contradicts one of them, that file is right.

A compiler for the language i++ built on LLVM, written in C++.

This project is separate from the Java reference compiler (`CompilerInfrastructure`). The two share only the
language specification and the `.ipp` test files, not the implementation. The shared branch of this repository is
`ipp-reference`.

## Language specification and shared tests

The specification is binding for this compiler. It lives in the repository of the Java reference compiler,
branch `ipp-reference`, together with the `.ipp` test files:

[`ippLang/CompilerInfrastructure`: `src/main/java/org/example/compiler/frontend/ipp/ipp-Specification.md`](https://github.com/ippLang/CompilerInfrastructure/blob/ipp-reference/src/main/java/org/example/compiler/frontend/ipp/ipp-Specification.md)

This repository includes that repository as a Git submodule in `external/CompilerInfrastructure/`, fixed to one
commit, so the specification and the tests always fit together. After `git clone`, fetch it with:

    git submodule update --init

Nothing is copied, and nothing in the submodule is changed here.

## Folder layout

    CompilerDevelopment/
      llvm-project/    LLVM source (git, branch main)
      llvm-build/      LLVM build folder (Ninja)
      llvm-install/    installed LLVM (headers, libraries, CMake files, tools such as llc, opt, ld.lld)
      ipp-llvm/        checkout of the branch main (no longer changed; the shared branch is ipp-reference)
      ipp-llvm-m<n>/   Git worktree of the work branch ipp-m<n> of stage M<n>, for example ipp-llvm-m0

`<n>` stands for the number of a stage, from 0 to 12 inclusive.

## LLVM build

LLVM is built with the GCC of CLion's Flatpak sandbox (Freedesktop SDK). Its libstdc++ is the oldest one on this
machine, so the libraries link both in CLion and on the host (newer GCC).

Configuration: `LLVM_ENABLE_PROJECTS=lld` (LLVM itself is always built), target `X86` (covers Windows and Linux x86-64), `Release` with assertions.
The exact commands are in `scripts/build-llvm.sh`.

## Build and test this project

In CLion: open the folder. CLion shows the presets `debug` and `release` from `CMakePresets.json` as CMake
profiles; its own default profile works as well, because `CMakeLists.txt` falls back to `../llvm-install`.
The tests appear as the run configuration *All CTest*.

In a terminal, inside CLion's Flatpak sandbox so that the same GCC is used as in CLion:

    flatpak run --command=bash com.jetbrains.CLion -c 'cmake --preset debug && cmake --build --preset debug && ctest --preset debug'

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
