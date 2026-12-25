#include "ContinuationStops.h"

#include "LexerStop.h"

namespace ipp::lexer {

void stopIfContinuedDirectiveNameIsBehindError(const CurrentLine& line) {
  if(line.directiveStart() == DirectiveStart::BehindError) {
    stopAtOpenQuestion("S11", "the \\ at the end of line " + llvm::Twine(line.number()) +
                                  " continues a directive whose name stands behind an error");
  }
}

void stopIfContinuedDirectiveNameIsBehindLiteralEnd(const CurrentLine& line) {
  if(line.directiveStart() == DirectiveStart::BehindLiteralEnd) {
    stopAtOpenQuestion("S12", "the \\ at the end of line " + llvm::Twine(line.number()) +
                                  " continues a directive whose name stands behind the end of a literal from an "
                                  "earlier line");
  }
}

void stopIfContinuedLineBeginsWithUnknownDirectiveName(const CurrentLine& line) {
  if(line.directiveStart() == DirectiveStart::UnknownName) {
    stopAtOpenQuestion("without a number", "the \\ at the end of line " + llvm::Twine(line.number()) +
                                               " stands behind a # that begins no directive name");
  }
}

void stopIfContinuedDirectiveEndsLiteralOfEarlierLine(const CurrentLine& line) {
  if(line.endsLiteralOfEarlierLine()) {
    stopAtOpenQuestion("S9", "the \\ at the end of line " + llvm::Twine(line.number()) +
                                 " stands behind a literal of several lines that began in the directive");
  }
}

} // namespace ipp::lexer
