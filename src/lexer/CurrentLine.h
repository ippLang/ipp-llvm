#pragma once

#include "Token.h"

namespace ipp::lexer {

/// How the directive begins that the current line belongs to, if there is one, and whether the spec in the state
/// `fe3eea1` is clear that it is a directive. A line that continues a directive belongs to this directive. If a literal
/// of several lines begins in a directive, or behind a `#` that counts as `UnknownName`, the line on which it ends
/// belongs to the same one. What else stands on such a line does not change this.
///
/// - `None`: the line belongs to no directive.
/// - `FirstOnItsLine`: only whitespace and comments stand before the directive name on its line, so it is a directive
///   (spec 16.1).
/// - `BehindError`: no token and no `#` with another name stands before it, but another error that begins on this line
///   (question S11).
/// - `BehindLiteralEnd`: no token stands before it except the end of a literal from an earlier line, and no error
///   begins on this line before it (question S12).
/// - `UnknownName`: it is no directive name but a `#` with another name, and no token stands before it on its line
///   except the end of a literal from an earlier line (question S18). A directive name behind it does not change this.
///
/// **Sources:** spec 16.1 (a directive is the first token on its line), spec 2.1 (comments before a directive name),
/// spec 2.10 (directive names); work plan, stage M1, *Offene Fragen*, S11, S12 and S18.
enum class DirectiveStart { None, FirstOnItsLine, BehindError, BehindLiteralEnd, UnknownName };

/// Knows what the lexer has read on the current line: whether the line belongs to a directive, and what a token that
/// comes next on it records about the line.
///
/// A directive ends at the end of its line, also at a line break in a block comment (spec 2.1 and 16.1). It goes on
/// behind a `\` directly before the line break (`continueDirective`) and, until question S9 is in the spec, behind a
/// literal of several lines (`noteLiteral`, `noteMalformedLiteral`).
///
/// **Sources:** spec 2.1, 2.10 and 16.1; docs/fragen.md, L6; work plan, stage M1, item 3 and *Offene Fragen*, S8, S9,
/// S11, S12 and S18.
class CurrentLine final {
public:
  /// Begins `line` as a line that belongs to no directive, unless it is already the current line.
  void enter(int line);

  /// Begins `line`, the line behind a `\` that continues the directive of the current line.
  void continueDirective(int line);

  /// `token` with what stands before it on the current line.
  [[nodiscard]] Token withLine(const Token& token) const;

  /// A tab outside a comment and a literal was read.
  void noteTab();

  /// Something that begins and ends on this line was reported as an error and gives no token.
  void noteError();

  /// A `#` that begins no directive name was reported as an error.
  void noteUnknownDirectiveName();

  /// A token that is neither a directive name nor a literal between quotes was read.
  void noteToken();

  /// A directive name was read.
  void noteDirectiveName();

  /// A well-formed literal between quotes was read; the line on which it ends becomes the current line.
  void noteLiteral(const Token& literal);

  /// Like `noteLiteral`, but the literal is malformed; `literal` is the token that it would be.
  void noteMalformedLiteral(const Token& literal);

  /// The number of this line in the module, from 1.
  [[nodiscard]] int number() const;

  /// How the directive begins that this line belongs to.
  [[nodiscard]] DirectiveStart directiveStart() const;

  /// Tells whether a literal between quotes that began on an earlier line ends on this line.
  [[nodiscard]] bool endsLiteralOfEarlierLine() const;

private:
  /// Everything known about one line; the defaults hold for a line on which nothing has been read.
  struct State {
    int line = 1;
    bool continuesDirective = false;
    bool hasTab = false;
    bool hasError = false;
    bool hasToken = false;
    bool endsLiteral = false;
    bool endsMalformedLiteral = false;
    DirectiveStart directiveStart = DirectiveStart::None;
  };

  // How a directive begins whose name comes next on this line, if no token stands before it.
  [[nodiscard]] DirectiveStart startOfDirectiveNameHere() const;

  void enterLineOfLiteralEnd(const Token& literal);

  State state;
};

} // namespace ipp::lexer
