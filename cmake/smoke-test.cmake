# Smoke test: ippc writes an object file, it is linked and run, the exit code must be 42.
#
# Called by CTest (see cmake/SmokeTests.cmake) with:
#   -DIPPC=<path to ippc>  -DWORK_DIR=<folder for the output files>  -DPLATFORM=linux|windows
#   linux:   -DLINKER=<C or C++ compiler used as linker>
#   windows: -DLLD_LINK=<lld-link>  -DWINE=<wine command; "|" separates arguments, e.g. "flatpak-spawn|--host|wine">

file(MAKE_DIRECTORY "${WORK_DIR}")

function(run_or_fail)
  execute_process(COMMAND ${ARGN}
    RESULT_VARIABLE exit_code OUTPUT_VARIABLE standard_output ERROR_VARIABLE error_output)
  if(NOT exit_code EQUAL 0)
    message(FATAL_ERROR "command failed (${exit_code}): ${ARGN}\n${standard_output}${error_output}")
  endif()
endfunction()

if(PLATFORM STREQUAL "linux")
  set(object_file "${WORK_DIR}/smoke.o")
  set(program_file "${WORK_DIR}/smoke")
  run_or_fail("${IPPC}" "${object_file}")
  run_or_fail("${LINKER}" "${object_file}" -o "${program_file}")
  execute_process(COMMAND "${program_file}" RESULT_VARIABLE program_exit_code)
elseif(PLATFORM STREQUAL "windows")
  set(object_file "${WORK_DIR}/smoke.obj")
  set(program_file "${WORK_DIR}/smoke.exe")
  run_or_fail("${IPPC}" "${object_file}" x86_64-pc-windows-msvc)
  # No C runtime and no Windows SDK: the entry point main returns the exit code itself.
  run_or_fail("${LLD_LINK}" /entry:main /subsystem:console /nodefaultlib "${object_file}" "/out:${program_file}")
  string(REPLACE "|" ";" wine_command "${WINE}")
  execute_process(COMMAND ${wine_command} "${program_file}"
    RESULT_VARIABLE program_exit_code OUTPUT_QUIET ERROR_QUIET)
else()
  message(FATAL_ERROR "unknown PLATFORM '${PLATFORM}'")
endif()

if(NOT program_exit_code EQUAL 42)
  message(FATAL_ERROR "${program_file} returned '${program_exit_code}', expected 42")
endif()
message(STATUS "${program_file} returned 42")
