# Test harness, unit tests and checks of this repository (docs/entwurf.md, sections 7 and 9.1).

set(IPP_TEST_FILES_ROOT "${CMAKE_SOURCE_DIR}/external/CompilerInfrastructure/src/test/resources/ipp")
set(IPP_CURRENT_STAGE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/current-stage.txt")
set(IPP_KNOWN_DEVIATIONS_FILE "${CMAKE_CURRENT_SOURCE_DIR}/known-deviations.txt")
set(IPP_REGISTERED_TESTS_FILE "${CMAKE_BINARY_DIR}/registered-tests.txt")

add_library(ipp-test-harness STATIC
  harness/CurrentStage.cpp
  harness/ExitCode.cpp
  harness/HeaderComment.cpp
  harness/KnownDeviations.cpp
  harness/LexerStageCheck.cpp
  harness/MarkerComparison.cpp
  harness/Markers.cpp
  harness/NotBuiltStageCheck.cpp
  harness/Phase.cpp
  harness/PhaseStageRule.cpp
  harness/PhaseTest.cpp
  harness/Stage.cpp
  harness/StageChecks.cpp
  harness/StagePipeline.cpp
  harness/StageRequirement.cpp
  harness/TestFolder.cpp
  harness/TextFile.cpp
  harness/TextLines.cpp
  harness/Utf8.cpp
  harness/Whitespace.cpp)
target_include_directories(ipp-test-harness PUBLIC harness)
ipp_use_llvm_headers(ipp-test-harness)
# llvm_unreachable after a complete switch (docs/entwurf.md, section 9.1, rule 2) and llvm::report_fatal_error.
target_link_libraries(ipp-test-harness PUBLIC LLVMSupport PRIVATE ipp::lexer)

add_executable(ipp-phase-test harness/PhaseTestMain.cpp)
target_link_libraries(ipp-phase-test PRIVATE ipp-test-harness)
target_compile_definitions(ipp-phase-test PRIVATE
  IPP_TEST_FILES_ROOT="${IPP_TEST_FILES_ROOT}"
  IPP_CURRENT_STAGE_FILE="${IPP_CURRENT_STAGE_FILE}"
  IPP_KNOWN_DEVIATIONS_FILE="${IPP_KNOWN_DEVIATIONS_FILE}")

add_executable(ipp-known-deviations harness/KnownDeviationsMain.cpp)
target_link_libraries(ipp-known-deviations PRIVATE ipp-test-harness)

# ---- Unit tests (GoogleTest from the LLVM installation, docs/entwurf.md, section 3) ----
add_executable(ipp-unit-tests
  unit/CurrentStageTest.cpp
  unit/ExitCodeTest.cpp
  unit/FixedStageCheck.cpp
  unit/HeaderCommentTest.cpp
  unit/KnownDeviationsTest.cpp
  unit/LexerStageCheckTest.cpp
  unit/MarkersTest.cpp
  unit/PhaseStageRuleTest.cpp
  unit/PhaseTestCase.cpp
  unit/PhaseTestOrderTest.cpp
  unit/PhaseTestStagesTest.cpp
  unit/StageChecksTest.cpp
  unit/StagePipelineTest.cpp
  unit/StageRequirementTest.cpp
  unit/StageTest.cpp
  unit/TestFolderTest.cpp
  unit/TextFileTest.cpp
  unit/TextLinesTest.cpp
  unit/Utf8Test.cpp
  unit/WhitespaceTest.cpp
  unit/diagnostics/DiagnosticReporterTest.cpp
  unit/diagnostics/MessageOriginTest.cpp
  unit/lexer/BrokenPreconditionTest.cpp
  unit/lexer/CharacterLiteralsTest.cpp
  unit/lexer/CommentsTest.cpp
  unit/lexer/DirectiveNamesTest.cpp
  unit/lexer/DirectivePartsTest.cpp
  unit/lexer/EscapeSequencesTest.cpp
  unit/lexer/FloatingPointLiteralsTest.cpp
  unit/lexer/IdentifiersTest.cpp
  unit/lexer/ImportPathTest.cpp
  unit/lexer/IntegerLiteralsTest.cpp
  unit/lexer/InvalidUtf8Test.cpp
  unit/lexer/KeywordsTest.cpp
  unit/lexer/LexedText.cpp
  unit/lexer/LexerStopTest.cpp
  unit/lexer/LineContinuationTest.cpp
  unit/lexer/LiteralChecks.cpp
  unit/lexer/LiteralErrorsTest.cpp
  unit/lexer/LongestMatchTest.cpp
  unit/lexer/NumberEndTest.cpp
  unit/lexer/NumberLiteralChecks.cpp
  unit/lexer/NumberSeparatorsTest.cpp
  unit/lexer/OperatorsTest.cpp
  unit/lexer/QuotedLiteralChecks.cpp
  unit/lexer/QuotedLiteralEndTest.cpp
  unit/lexer/SourceCursorTest.cpp
  unit/lexer/SourceFileTest.cpp
  unit/lexer/StringLiteralsTest.cpp
  unit/lexer/TextBlocksTest.cpp
  unit/lexer/TokenLineTest.cpp
  unit/lexer/TokenPositionTest.cpp
  unit/lexer/TokenStartTest.cpp
  unit/lexer/UnicodeCategoriesTest.cpp
  unit/lexer/Utf8DecoderTest.cpp
  unit/lexer/WhitespaceTest.cpp)
target_include_directories(ipp-unit-tests PRIVATE unit)
ipp_use_llvm_headers(ipp-unit-tests)
target_link_libraries(ipp-unit-tests PRIVATE ipp-test-harness ipp::lexer llvm_gtest_main llvm_gtest)
target_compile_definitions(ipp-unit-tests PRIVATE
  IPP_CURRENT_STAGE_FILE="${IPP_CURRENT_STAGE_FILE}"
  IPP_TEST_SCRATCH_DIR="${CMAKE_CURRENT_BINARY_DIR}/unit-test-scratch")
include(GoogleTest)
gtest_discover_tests(ipp-unit-tests)

# ---- Phase tests and known deviations ----
include(${CMAKE_SOURCE_DIR}/cmake/PhaseTests.cmake)
ipp_add_phase_tests("${IPP_TEST_FILES_ROOT}" "${IPP_REGISTERED_TESTS_FILE}")

add_test(NAME known-deviations
  COMMAND ipp-known-deviations "${IPP_KNOWN_DEVIATIONS_FILE}" "${IPP_REGISTERED_TESTS_FILE}")

# ---- Clean-code check (docs/entwurf.md, section 9.1, "Prüfung") ----
set(IPP_CLANG_TIDY "/app/extra/clion/bin/clang/linux/x64/bin/clang-tidy"
  CACHE FILEPATH "clang-tidy of CLion's Flatpak installation (docs/entwurf.md, section 9.1)")
# CLion's clang-tidy comes without clang's own headers (stddef.h, stdarg.h …); the same headers of the compiler of
# this build take their place.
execute_process(COMMAND ${CMAKE_CXX_COMPILER} -print-file-name=include
  OUTPUT_VARIABLE IPP_COMPILER_HEADERS_DIR OUTPUT_STRIP_TRAILING_WHITESPACE)
find_package(Python3 COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND)
  # The script itself exits with 77 when IPP_CLANG_TIDY does not exist, e.g. when ctest runs on the host.
  set(IPP_CLEAN_CODE_ARGUMENTS
    --source-dir "${CMAKE_SOURCE_DIR}" --build-dir "${CMAKE_BINARY_DIR}" --clang-tidy "${IPP_CLANG_TIDY}")
  if(IPP_COMPILER_HEADERS_DIR)
    list(APPEND IPP_CLEAN_CODE_ARGUMENTS --compiler-headers "${IPP_COMPILER_HEADERS_DIR}")
  endif()
  add_test(NAME clean-code
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/check-clean-code.py ${IPP_CLEAN_CODE_ARGUMENTS})
  set_tests_properties(clean-code PROPERTIES SKIP_RETURN_CODE 77)
else()
  ipp_add_skipped_test(clean-code "clean-code needs python3, which was not found")
endif()
