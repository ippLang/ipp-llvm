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
      unicode-15.0.0/  DerivedGeneralCategory.txt of the Unicode Character Database 15.0.0; needed only to generate
                       src/lexer/UnicodeTables.h again (command in the head comment of that file), not to build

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

Stage M2 (preprocessor), task M2.1 is done. The lexer is complete except for the cases of three questions (below); the
preprocessor is not built yet. These libraries exist:

- `ipp::diagnostics` (`src/diagnostics/`): collects errors and warnings (`DiagnosticReporter`) and defines the type of a
  position in the source text (`SourcePosition`).
- `ipp::lexer` (`src/lexer/`): reads UTF-8 text (a byte order mark at the start of the file is skipped) into the tokens of
  spec 2. Besides its kind, text and position, a token records what the preprocessor must know about its line
  (`TokenLine` in `src/lexer/Token.h`), above all whether the token begins a directive or belongs to one.
  Outside comments, literals and import paths, the lexer reports an error for each of the following and reads on behind
  it: a character that belongs to no token (for example `€`), a `#` that does not begin a directive name, together with
  the name behind it (`#foo`), and a `\` that does not continue a directive. A malformed literal, for example `10_0` or
  `"a\q"`, gives an error and no token. A closed string or text block with several wrong escape sequences gives one error
  for each of them; only what is wrong on the line of an opening `"""`, behind it, is one error together.

  The path of an import, for example `<geometry/3D.ipp>` behind `import`, is one token of the kind `ImportPath`. For a file
  that is not valid UTF-8, the lexer reports one error and returns no tokens at all.

  Three questions about rare cases are open, or their answer is not in use yet (`docs/fragen.md`, S43 to S45 and L11).
  Where one of them may matter, the lexer ends the process with `llvm::report_fatal_error` and the text
  `open question S<n>`, where `<n>` stands for 43, 44 or 45: a
  directive or an error between `import` or `from` and the `<` of a path (S43), the escape sequence `\\` at the end of a
  directive line in a literal or path that is not closed (S44), and a `\` in the path of an import (S45). The work plan,
  part 3, stage M2, *Offene Fragen*, lists the exact cases.

`src/main.cpp` (program `ippc`) does not use these libraries. It is only an environment smoke test: it creates the LLVM
IR for a `main` that returns 42 and writes an object file. It is not the i++ compiler yet.

The current stage is in `tests/current-stage.txt`. `ctest --preset debug` runs these CTest tests:

- `smoke-linux` (`cmake/smoke-test.cmake`): `ippc` writes `smoke.o`, the C++ compiler links it, the program must
  return 42.
- `smoke-windows`: `ippc` writes `smoke.obj` for `x86_64-pc-windows-msvc`, `lld-link` from the LLVM installation
  links it into `smoke.exe`, Wine runs it, and it must return 42. Inside CLion's Flatpak sandbox Wine is started on
  the host with `flatpak-spawn --host`. Without Wine or `lld-link` the test is still registered and skipped (exit
  code 77, the reason on standard output).
- Phase tests `<phase>:<path>`, e.g. `lexer:valid/arrays.ipp`: one per `.ipp` file under `valid/` and `invalid/` of
  the submodule's test folder and per phase (lexer, preprocessor, parser, analyzer), run by `ipp-phase-test`
  (`tests/harness/`). The lexer is registered in the harness (`createStageChecks`, `tests/harness/StageChecks.cpp`), and
  the 195 tests of the phase lexer run. The preprocessor is not built yet, so every test of the phases preprocessor, parser
  and analyzer is skipped, with the first of these reasons that applies:
  - `stage M<n> is later than current stage M2`, only in the phases parser and analyzer, if the file belongs to a stage
    after M2 (for the phase preprocessor, the stage of a file no longer matters from stage M2 on);
  - `phase lexer reports errors, see test lexer:invalid/lexer/<file>`, if the lexer reports errors in the file;
  - `phase preprocessor is not built yet`.
- `known-deviations`: checks the format of `tests/known-deviations.txt`, that every entry names an existing phase test
  and that no test has more than one entry.
- The unit tests of the harness (directly in `tests/unit/`) and of the libraries (`tests/unit/diagnostics/`,
  `tests/unit/lexer/`), with GoogleTest from the LLVM installation, one CTest test each.
- `clean-code`: `scripts/check-clean-code.py` runs CLion's `clang-tidy` with `.clang-tidy` over every `.cpp` file
  under `src/` and `tests/` (and the `.h` files they include from there), and checks every `.cpp` and `.h` file there
  (both without the samples in `tests/clean-code/samples/`) for the file length, the texts of `NOLINTNEXTLINE(readability-function-size)`,
  that every approved longer function is listed in the work plan, part 2.3, that the text `NOLINT` appears
  nowhere else, and that every `.h` file is included, directly or indirectly, by at least one `.cpp` file (for a header
  under `src/`: a `.cpp` file outside `tests/`). It first tests itself on the samples in `tests/clean-code/samples/`.
  If the build folder was configured outside CLion's sandbox and `ctest` runs there too, `clang-tidy` is not there and
  the test is skipped.

C++ files are formatted with `.clang-format`.

By hand:

    build/debug/ippc build/smoke.o
    cc build/smoke.o -o build/smoke && build/smoke; echo $?     # prints 42
