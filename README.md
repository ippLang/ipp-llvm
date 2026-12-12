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

## Build this project

In CLion: open the folder; CLion picks up the presets `debug` and `release` from `CMakePresets.json`.

In a terminal:

    cmake --preset debug
    cmake --build --preset debug

## Current state

`src/main.cpp` is only an environment smoke test: it creates the LLVM IR for a `main` that returns 42 and writes an
object file. It is not the i++ compiler yet.

    build/debug/ippc build/smoke.o
    cc build/smoke.o -o build/smoke && build/smoke; echo $?     # prints 42

Windows target, linked with the lld-link from the LLVM build and run with Wine:

    build/debug/ippc build/smoke.obj x86_64-pc-windows-msvc
    ../llvm-install/bin/lld-link /entry:main /subsystem:console /nodefaultlib build/smoke.obj /out:build/smoke.exe
    wine build/smoke.exe; echo $?                                 # prints 42
