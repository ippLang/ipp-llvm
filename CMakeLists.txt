cmake_minimum_required(VERSION 3.20)
project(ipp-llvm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# LLVM is found through LLVM_DIR (set in CMakePresets.json) and must point to
# <llvm-install>/lib/cmake/llvm.
find_package(LLVM REQUIRED CONFIG)
message(STATUS "Using LLVM ${LLVM_PACKAGE_VERSION} from ${LLVM_DIR}")

add_executable(ippc src/main.cpp)

target_include_directories(ippc SYSTEM PRIVATE ${LLVM_INCLUDE_DIRS})
separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})
target_compile_definitions(ippc PRIVATE ${LLVM_DEFINITIONS_LIST})

# LLVM is built without RTTI and exceptions (default); code that derives from
# LLVM classes has to match that.
if(NOT LLVM_ENABLE_RTTI)
  target_compile_options(ippc PRIVATE -fno-rtti)
endif()

llvm_map_components_to_libnames(IPP_LLVM_LIBS
  core support irreader passes target targetparser
  x86codegen x86asmparser x86desc x86info)
target_link_libraries(ippc PRIVATE ${IPP_LLVM_LIBS})
