# Environment smoke tests (README.md, "Current state"): ippc writes an object file that returns 42; it is linked and
# run on Linux and, with lld-link and Wine, as a Windows program.

add_test(NAME smoke-linux
  COMMAND ${CMAKE_COMMAND}
    -DIPPC=$<TARGET_FILE:ippc> -DWORK_DIR=${CMAKE_BINARY_DIR}/smoke-linux -DPLATFORM=linux
    -DLINKER=${CMAKE_CXX_COMPILER}
    -P ${CMAKE_SOURCE_DIR}/cmake/smoke-test.cmake)

# Sets IPP_WINE_COMMAND to the command that starts Wine, or to "" without Wine. Wine is not inside CLion's Flatpak
# sandbox, so there it is started on the host. "|" separates the arguments, because a ";" in a -D value of a test
# command would split it.
function(ipp_find_wine)
  find_program(IPP_WINE wine)
  set(wine_command "")
  if(IPP_WINE)
    set(wine_command "${IPP_WINE}")
  elseif(DEFINED ENV{FLATPAK_ID})
    execute_process(COMMAND flatpak-spawn --host sh -c "command -v wine"
      RESULT_VARIABLE host_wine_result OUTPUT_QUIET ERROR_QUIET)
    if(host_wine_result EQUAL 0)
      set(wine_command "flatpak-spawn|--host|wine")
    endif()
  endif()
  set(IPP_WINE_COMMAND "${wine_command}" PARENT_SCOPE)
endfunction()

find_program(IPP_LLD_LINK lld-link HINTS ${LLVM_TOOLS_BINARY_DIR} NO_DEFAULT_PATH)
ipp_find_wine()

if(IPP_LLD_LINK AND IPP_WINE_COMMAND)
  add_test(NAME smoke-windows
    COMMAND ${CMAKE_COMMAND}
      -DIPPC=$<TARGET_FILE:ippc> -DWORK_DIR=${CMAKE_BINARY_DIR}/smoke-windows -DPLATFORM=windows
      -DLLD_LINK=${IPP_LLD_LINK} -DWINE=${IPP_WINE_COMMAND}
      -P ${CMAKE_SOURCE_DIR}/cmake/smoke-test.cmake)
else()
  ipp_add_skipped_test(smoke-windows
    "smoke-windows needs lld-link and Wine (lld-link: '${IPP_LLD_LINK}', wine: '${IPP_WINE_COMMAND}')")
endif()
