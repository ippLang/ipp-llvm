# A test whose prerequisite is missing is registered and skipped, not left out (docs/entwurf.md, section 7).
function(ipp_add_skipped_test test_name reason)
  add_test(NAME ${test_name}
    COMMAND ${CMAKE_COMMAND} "-DREASON=${reason}" -P ${CMAKE_SOURCE_DIR}/cmake/skip-test.cmake)
  set_tests_properties(${test_name} PROPERTIES SKIP_RETURN_CODE 77)
endfunction()
