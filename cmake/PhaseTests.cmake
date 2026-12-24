# Phase tests (docs/entwurf.md, section 7): one CTest test per .ipp file under valid/ and invalid/ and per phase,
# named <phase>:<path relative to ipp/>, e.g. lexer:valid/arrays.ipp. Files under programs/ (from M7) and run/
# (from M3) get no phase test yet (docs/arbeitsplan.md, task M0.2, item 3).
#
# ipp_add_phase_tests(<ipp folder> <file that receives the names of all registered tests>)
function(ipp_add_phase_tests ipp_folder test_names_file)
  # CONFIGURE_DEPENDS: a new .ipp file after an update of the submodule registers its tests without a manual
  # reconfigure.
  file(GLOB_RECURSE test_files RELATIVE "${ipp_folder}" CONFIGURE_DEPENDS
    "${ipp_folder}/valid/*.ipp" "${ipp_folder}/invalid/*.ipp")
  list(SORT test_files)
  list(LENGTH test_files file_count)
  # Without this error the phase tests would be missing silently and ctest would still report success.
  if(file_count EQUAL 0)
    message(FATAL_ERROR "no .ipp files under valid/ and invalid/ of ${ipp_folder}: "
      "run 'git submodule update --init' in ${CMAKE_SOURCE_DIR}")
  endif()
  set(test_names "")
  foreach(phase IN ITEMS lexer preprocessor parser analyzer)
    foreach(test_file IN LISTS test_files)
      set(test_name "${phase}:${test_file}")
      add_test(NAME "${test_name}" COMMAND ipp-phase-test ${phase} "${test_file}")
      set_tests_properties("${test_name}" PROPERTIES SKIP_RETURN_CODE 77)
      string(APPEND test_names "${test_name}\n")
    endforeach()
  endforeach()
  file(WRITE "${test_names_file}" "${test_names}")
  message(STATUS "Phase tests: ${file_count} .ipp files under valid/ and invalid/, 4 phases each")
endfunction()
