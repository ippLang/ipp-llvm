# Ends a CTest test as skipped (docs/entwurf.md, section 7): prints REASON on standard output and exits with 77, the
# SKIP_RETURN_CODE of the test. Called by tests that cannot find a prerequisite, for example Wine:
#   cmake -DREASON=<text> -P skip-test.cmake

execute_process(COMMAND ${CMAKE_COMMAND} -E echo "${REASON}")
cmake_language(EXIT 77)
