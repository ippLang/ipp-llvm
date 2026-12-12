cmake_minimum_required(VERSION 3.20)
project(ipp-llvm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# LLVM is found through LLVM_DIR, which must point to <llvm-install>/lib/cmake/llvm.
# Default: the llvm-install folder next to this project (README.md, "Folder layout").
if(NOT LLVM_DIR)
  set(LLVM_DIR "${CMAKE_SOURCE_DIR}/../llvm-install/lib/cmake/llvm" CACHE PATH "LLVM CMake package folder")
endif()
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

# ---- Tests (CTest) ----------------------------------------------------------
enable_testing()

add_test(NAME smoke-linux
  COMMAND ${CMAKE_COMMAND}
    -DIPPC=$<TARGET_FILE:ippc> -DWORK_DIR=${CMAKE_BINARY_DIR}/smoke-linux -DPLATFORM=linux
    -DLINKER=${CMAKE_CXX_COMPILER}
    -P ${CMAKE_SOURCE_DIR}/cmake/smoke-test.cmake)

# Windows: link with lld-link from the LLVM build, run with Wine. Inside a Flatpak
# (CLion) Wine is not in the sandbox, so it is started on the host.
find_program(IPP_LLD_LINK lld-link HINTS ${LLVM_TOOLS_BINARY_DIR} NO_DEFAULT_PATH)
find_program(IPP_WINE wine)
set(IPP_WINE_COMMAND "")
if(IPP_WINE)
  set(IPP_WINE_COMMAND "${IPP_WINE}")
elseif(DEFINED ENV{FLATPAK_ID})
  execute_process(COMMAND flatpak-spawn --host sh -c "command -v wine"
    RESULT_VARIABLE IPP_HOST_WINE_RC OUTPUT_QUIET ERROR_QUIET)
  if(IPP_HOST_WINE_RC EQUAL 0)
    set(IPP_WINE_COMMAND "flatpak-spawn|--host|wine")   # "|" separates the arguments
  endif()
endif()

if(IPP_LLD_LINK AND IPP_WINE_COMMAND)
  add_test(NAME smoke-windows
    COMMAND ${CMAKE_COMMAND}
      -DIPPC=$<TARGET_FILE:ippc> -DWORK_DIR=${CMAKE_BINARY_DIR}/smoke-windows -DPLATFORM=windows
      -DLLD_LINK=${IPP_LLD_LINK} -DWINE=${IPP_WINE_COMMAND}
      -P ${CMAKE_SOURCE_DIR}/cmake/smoke-test.cmake)
else()
  message(STATUS "smoke-windows test disabled (lld-link: ${IPP_LLD_LINK}, wine: '${IPP_WINE_COMMAND}')")
endif()
