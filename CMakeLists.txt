# 3.29: cmake/skip-test.cmake ends a skipped test with cmake_language(EXIT 77).
cmake_minimum_required(VERSION 3.29)
project(ipp-llvm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# No C++20 modules: without this, CMake adds GCC's module-scanning flags to compile_commands.json, which clang-tidy
# rejects as unknown arguments.
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
# clang-tidy reads the compiler flags of every file from compile_commands.json (test clean-code).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# LLVM is found through LLVM_DIR, which must point to <llvm-install>/lib/cmake/llvm.
# Default: the llvm-install folder next to this project (README.md, "Folder layout"), so that CLion's own profile
# works without the presets.
if(NOT LLVM_DIR)
  set(LLVM_DIR "${CMAKE_SOURCE_DIR}/../llvm-install/lib/cmake/llvm" CACHE PATH "LLVM CMake package folder")
endif()
find_package(LLVM REQUIRED CONFIG)
message(STATUS "Using LLVM ${LLVM_PACKAGE_VERSION} from ${LLVM_DIR}")

# Every target of this repository (docs/entwurf.md, section 9): -Werror=switch turns a forgotten case of an
# enum class into a compile error.
add_compile_options(-Wall -Wextra -Werror=switch)
# LLVM is built without RTTI (its default); code that uses LLVM classes or links LLVM libraries has to match.
if(NOT LLVM_ENABLE_RTTI)
  add_compile_options(-fno-rtti)
endif()

separate_arguments(IPP_LLVM_DEFINITIONS NATIVE_COMMAND "${LLVM_DEFINITIONS}")

# Makes the LLVM headers usable in a target; SYSTEM keeps the warnings of LLVM's headers out of our build.
function(ipp_use_llvm_headers target_name)
  target_include_directories(${target_name} SYSTEM PRIVATE ${LLVM_INCLUDE_DIRS})
  target_compile_definitions(${target_name} PRIVATE ${IPP_LLVM_DEFINITIONS})
endfunction()

add_executable(ippc src/main.cpp)
ipp_use_llvm_headers(ippc)
llvm_map_components_to_libnames(IPP_LLVM_LIBRARIES
  core support irreader passes target targetparser
  x86codegen x86asmparser x86desc x86info)
target_link_libraries(ippc PRIVATE ${IPP_LLVM_LIBRARIES})

# ---- Compiler libraries (docs/entwurf.md, section 6.1) -----------------------
add_subdirectory(src/diagnostics)
add_subdirectory(src/lexer)

# ---- Tests (CTest) ----------------------------------------------------------
enable_testing()
include(cmake/SkippedTest.cmake)
include(cmake/SmokeTests.cmake)
add_subdirectory(tests)
