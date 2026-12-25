# ipp::diagnostics: diagnostics and positions, shared by every stage of the compiler (docs/entwurf.md, section 6.1).
add_library(ipp-diagnostics STATIC
  DiagnosticReporter.cpp
  MessageOrigin.cpp)
add_library(ipp::diagnostics ALIAS ipp-diagnostics)
# Users include the headers as "diagnostics/<name>.h".
target_include_directories(ipp-diagnostics PUBLIC "${PROJECT_SOURCE_DIR}/src")
ipp_use_llvm_headers(ipp-diagnostics)
# llvm_unreachable after a complete switch (docs/entwurf.md, section 9.1, rule 2).
target_link_libraries(ipp-diagnostics PRIVATE LLVMSupport)
