# Smoke test: ippc writes an object file, it is linked and run, the exit code must be 42.
#
# Called by CTest (see CMakeLists.txt) with:
#   -DIPPC=<path to ippc>  -DWORK_DIR=<folder for the output files>  -DPLATFORM=linux|windows
#   linux:   -DLINKER=<C or C++ compiler used as linker>
#   windows: -DLLD_LINK=<lld-link>  -DWINE=<wine command; "|" separates arguments, e.g. "flatpak-spawn|--host|wine">

file(MAKE_DIRECTORY "${WORK_DIR}")

function(run)
  execute_process(COMMAND ${ARGN} RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE err)
  if(NOT rc EQUAL 0)
    message(FATAL_ERROR "command failed (${rc}): ${ARGN}\n${out}${err}")
  endif()
endfunction()

if(PLATFORM STREQUAL "linux")
  set(obj "${WORK_DIR}/smoke.o")
  set(exe "${WORK_DIR}/smoke")
  run("${IPPC}" "${obj}")
  run("${LINKER}" "${obj}" -o "${exe}")
  execute_process(COMMAND "${exe}" RESULT_VARIABLE code)
elseif(PLATFORM STREQUAL "windows")
  set(obj "${WORK_DIR}/smoke.obj")
  set(exe "${WORK_DIR}/smoke.exe")
  run("${IPPC}" "${obj}" x86_64-pc-windows-msvc)
  run("${LLD_LINK}" /entry:main /subsystem:console /nodefaultlib "${obj}" "/out:${exe}")
  string(REPLACE "|" ";" wine_command "${WINE}")
  execute_process(COMMAND ${wine_command} "${exe}" RESULT_VARIABLE code OUTPUT_QUIET ERROR_QUIET)
else()
  message(FATAL_ERROR "unknown PLATFORM '${PLATFORM}'")
endif()

if(NOT code EQUAL 42)
  message(FATAL_ERROR "${exe} returned '${code}', expected 42")
endif()
message(STATUS "${exe} returned 42")
