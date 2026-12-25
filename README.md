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
commit, so the specification and the tests always fit together. The submodule exists on the branch `ipp-reference`, not
on the default branch `main`. Clone and fetch it with:

    git clone -b ipp-reference https://github.com/ippLang/ipp-llvm.git
    cd ipp-llvm
    git submodule update --init

Nothing is copied, and nothing in the submodule is changed here.

## Folder layout

    CompilerDevelopment/
      llvm-project/    LLVM source (git, branch main)
      llvm-build/      LLVM build folder (Ninja)
      llvm-install/    installed LLVM (headers, libraries, CMake files, tools such as llc, opt, ld.lld)
      ipp-llvm/        main checkout (branch ipp-reference after the clone command above, main in older checkouts);
                       no work happens here
      ipp-llvm-m<n>/   Git worktree of the work branch ipp-m<n> of stage M<n>, for example ipp-llvm-m0

`<n>` stands for the number of a stage, from 0 to 12 inclusive.

## LLVM build

LLVM is built with the GCC of CLion's Flatpak sandbox (Freedesktop SDK). Its libstdc++ is the oldest one on this
machine, so the libraries link both in CLion and on the host (newer GCC).

Configuration: `LLVM_ENABLE_PROJECTS=lld` (LLVM itself is always built), target `X86` (covers Windows and Linux x86-64), `Release` with assertions,
`LLVM_INSTALL_GTEST=ON` (installs LLVM's GoogleTest for the unit tests of this project).
The exact commands are in `scripts/build-llvm.sh`.

## Build and test this project

In CLion: open the folder. CLion shows the presets `debug` and `release` from `CMakePresets.json` as CMake
profiles; its own default profile works as well, because `CMakeLists.txt` falls back to `../llvm-install`.
The tests appear as the run configuration *All CTest*.

In a terminal, inside CLion's Flatpak sandbox so that the same GCC is used as in CLion:

    flatpak run --command=bash com.jetbrains.CLion -c 'cmake --preset debug && cmake --build --preset debug && ctest --preset debug'

Configure, build and run `ctest` in the same environment. A build folder configured inside the sandbox contains paths
that exist only there; `ctest` on the host then reports failures instead of skipped tests.

## Current state

Stage M0 (setup). `src/main.cpp` is only an environment smoke test: it creates the LLVM IR for a `main` that returns
42 and writes an object file. It is not the i++ compiler yet.

The current stage is in `tests/current-stage.txt`. `ctest --preset debug` runs these CTest tests:

- `smoke-linux` (`cmake/smoke-test.cmake`): `ippc` writes `smoke.o`, the C++ compiler links it, the program must
  return 42.
- `smoke-windows`: `ippc` writes `smoke.obj` for `x86_64-pc-windows-msvc`, `lld-link` from the LLVM installation
  links it into `smoke.exe`, Wine runs it, and it must return 42. Inside CLion's Flatpak sandbox Wine is started on
  the host with `flatpak-spawn --host`. Without Wine or `lld-link` the test is still registered and skipped (exit
  code 77, the reason on standard output).
- Phase tests `<phase>:<path>`, e.g. `lexer:valid/arrays.ipp`: one per `.ipp` file under `valid/` and `invalid/` of
  the submodule's test folder and per phase (lexer, preprocessor, parser, analyzer), run by `ipp-phase-test`
  (`tests/harness/`). No part of the compiler pipeline exists yet, and every test file belongs to stage M1 or later,
  so every phase test is skipped with the reason `stage M<n> is later than current stage M0`.
- `known-deviations`: checks the format of `tests/known-deviations.txt`, that every entry names a registered test
  and that no test has more than one entry.
- The unit tests of the harness (`tests/unit/`, GoogleTest from the LLVM installation), one CTest test each.
- `clean-code`: `scripts/check-clean-code.py` runs CLion's `clang-tidy` with `.clang-tidy` over every `.cpp` file
  under `src/` and `tests/` (and the `.h` files they include from there), and checks every `.cpp` and `.h` file there
  (both without the samples in `tests/clean-code/samples/`) for the file length, the texts of `NOLINTNEXTLINE(readability-function-size)`,
  that every approved longer function is listed in the work plan, part 2.3, that the text `NOLINT` appears
  nowhere else, and that every `.h` file is included, directly or indirectly, by at least one `.cpp` file (for a header
  under `src/`: a `.cpp` file outside `tests/`). It first tests itself on the samples in `tests/clean-code/samples/`.
  If the build folder was configured outside CLion's sandbox (no `clang-tidy`), it is skipped.

C++ files are formatted with `.clang-format`.

By hand:

    build/debug/ippc build/smoke.o
    cc build/smoke.o -o build/smoke && build/smoke; echo $?     # prints 42
