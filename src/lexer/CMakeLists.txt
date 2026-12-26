# ipp::lexer: the first stage of the compiler, source text to tokens (docs/entwurf.md, sections 6.1 and 6.2).
add_library(ipp-lexer STATIC
  BrokenPrecondition.cpp
  CodePointName.cpp
  Comments.cpp
  CurrentLine.cpp
  DirectiveContinuation.cpp
  DirectiveNameReader.cpp
  EscapeSequences.cpp
  IdentifierReader.cpp
  ImportPathContext.cpp
  ImportPathReader.cpp
  KeywordTable.cpp
  Lexer.cpp
  LexerErrors.cpp
  LexerStop.cpp
  ModuleReader.cpp
  NumberReader.cpp
  NumberRules.cpp
  OperatorReader.cpp
  QuotedLiteralReader.cpp
  QuotedLiteralRules.cpp
  SourceCursor.cpp
  TokenStart.cpp
  TokenTable.cpp
  UnicodeCategories.cpp
  Utf8Decoder.cpp)
add_library(ipp::lexer ALIAS ipp-lexer)
# Users include the headers as "lexer/<name>.h".
target_include_directories(ipp-lexer PUBLIC "${PROJECT_SOURCE_DIR}/src")
ipp_use_llvm_headers(ipp-lexer)
# llvm::report_fatal_error for the stops and for broken preconditions of the lexer (docs/entwurf.md, section 9).
target_link_libraries(ipp-lexer PUBLIC ipp::diagnostics PRIVATE LLVMSupport)
