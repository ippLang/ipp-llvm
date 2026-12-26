#pragma once

#include "Token.h"

namespace ipp::lexer {

/// Knows what the lexer has read on the current line and decides which directive the line belongs to. This is the only
/// place that decides it: a token records the result (`TokenLine`), and the preprocessor reads it there.
///
/// A line begins a directive with its first `#` if only whitespace and comments stand before it on this line and the
/// line does not belong to a directive already. So nothing else may stand there: no token (spec 16.1), nothing that was
/// reported as an error (docs/fragen.md, S11), no end of a literal from an earlier line (S12). It is a directive with a
/// wrong name if the `#` begins no directive name (S18).
///
/// A directive ends at the end of its line, also at a line break in a block comment (spec 2.1 and 16.1). It goes on
/// behind a `\` directly before the line break (`continueDirective`; L6, S18 and S19) and on the line on which a
/// literal of several lines ends that began in the directive, well-formed or malformed (`record`,
/// `noteMalformedLiteral`; S9). On a line that belongs to a directive, a further `#` begins nothing new.
///
/// **Sources:** spec 2.1 (whitespace and comments before a directive name), 2.10 and 16.1; docs/fragen.md, L6, S8, S9,
/// S11, S12, S18 and S19.
class CurrentLine final {
public:
  /// Begins `line` as a line that belongs to no directive, unless it is already the current line.
  void enter(int line);

  /// Begins `line`, the line behind a `\` that continues the directive of the current line.
  void continueDirective(int line);

  /// `token`, which was read next on this line, with what it records about the line. It is no directive name. The line
  /// on which it ends becomes the current line.
  [[nodiscard]] Token record(const Token& token);

  /// The same for the directive name `name`, which begins a directive if `canBeginDirective` holds.
  [[nodiscard]] Token recordDirectiveName(const Token& name);

  /// Something that begins and ends on this line was reported as an error and gives no token.
  void noteError();

  /// The `#` that comes next begins no directive name and was reported as an error, and `canBeginDirective` holds: it
  /// begins a directive with a wrong name.
  void beginUnknownDirective();

  /// A malformed literal between quotes was reported; `literal` is the token that it would be. The line on which it
  /// ends becomes the current line.
  void noteMalformedLiteral(const Token& literal);

  /// Tells whether a `#` that comes next begins a directive.
  [[nodiscard]] bool canBeginDirective() const;

  /// The part of a token that comes next on this line, unless it is a directive name that begins a directive. `None`
  /// means that the line belongs to no directive so far.
  [[nodiscard]] DirectivePart directivePart() const;

private:
  /// Everything known about one line; the defaults hold for a line on which nothing has been read. `directivePart` is
  /// the part of a token that comes next, `isOccupied` tells that something else than whitespace and comments stands
  /// on the line.
  struct State {
    int line = 1;
    DirectivePart directivePart = DirectivePart::None;
    bool continuesDirective = false;
    bool isOccupied = false;
    bool hasError = false;
  };

  // Moves to the line on which `token` ends, if it is another one; the directive goes on there.
  void enterLineOfTokenEnd(const Token& token);

  State state;
};

} // namespace ipp::lexer
