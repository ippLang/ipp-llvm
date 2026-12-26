#pragma once

#include "Token.h"

namespace ipp::lexer {

/// What stands last in the code outside directives or in one directive, as far as it matters for a `<` that comes next.
///
/// - `NoImport`: no token, or as the last token another one than `import` and `from`.
/// - `Import`: the token `import` or `from`, and nothing behind it.
/// - `ErrorBehindImport`: `import` or `from`, and behind it something that was reported as an error and gives no token.
/// - `UnclosedPathBehindImport`: `import` or `from`, and behind it a path without `>`; the `import` has had its path.
///
/// **Sources:** spec 12.3 (the path of an import); docs/fragen.md, S7, S17 and S43.
enum class BeforeLess { NoImport, Import, ErrorBehindImport, UnclosedPathBehindImport };

/// Follows what the lexer reads and decides whether a `<` begins the path of an import or is an operator.
///
/// In a directive, a `<` begins a path if the last token of this directive before it is `import` or `from`. Outside
/// directives it begins one if the last token outside directives before it is `import` or `from` and no directive has
/// begun between the two. The code outside never looks back into a directive: behind `#define I import`, a `<` on the
/// next line is the operator. Whitespace, comments and line breaks that do not end the directive change nothing between
/// `import` and `<`. Behind a path without `>`, the `import` has had its path, and a `<` is the operator (S17), unless
/// a directive stands between the two (S43, below).
///
/// What a directive or an error between `import` or `from` and a `<` changes is an open question (docs/fragen.md, S43).
/// `lessBeginsPath` stops the compiler in these cases (work plan, stage M2, *Offene Fragen*):
///
/// - Parts 1 and 3, only outside directives: a directive has begun behind the last token outside directives, and this
///   one or an earlier one of the file began when the last token outside directives was `import` or `from`. If only the
///   first condition holds, the `<` is the operator. The second one is never taken back, because the lexer does not
///   know which branches of a block are left out: in `import`, `#ifdef A`, `"x.ipp"`, `#else`, `<b c.ipp>`, `#endif`
///   the `import` may belong to both paths (part 1), and in `import`, `#ifdef A`, `"x.ipp"`, `#endif`, `<b c.ipp>` it
///   may belong to the second one if the branch is left out (part 3). So the compiler also stops where the options do
///   not differ.
/// - Part 2, also in a directive: the `<` would begin a path, but an error that gives no token stands between the
///   `import` or `from` and it.
///
/// **Sources:** spec 12.3 (`import <path>`, `from <path>`); docs/fragen.md, S7, S17 and S43.
class ImportPathContext final {
public:
  /// `token` was read; `token.line` tells whether it belongs to a directive.
  void noteToken(const Token& token);

  /// A `#` that begins no directive name was reported as an error and begins a directive.
  void noteUnknownDirective();

  /// Something else was reported as an error and gives no token; `part` is the part of a token that stood there.
  void noteError(DirectivePart part);

  /// The path of an import without `>` was reported; `part` is the part of a token that stood there.
  void noteUnclosedPath(DirectivePart part);

  /// Tells whether the `<` that comes next on `line` begins the path of an import; `part` is the part of a token that
  /// stands there. Stops the compiler at the open question S43.
  [[nodiscard]] bool lessBeginsPath(DirectivePart part, int line) const;

private:
  void beginDirective();

  [[nodiscard]] BeforeLess& stateFor(DirectivePart part);

  BeforeLess inCode = BeforeLess::NoImport;
  // Of the directive that began last.
  BeforeLess inDirective = BeforeLess::NoImport;
  // The two conditions of S43, parts 1 and 3.
  bool hasDirectiveBehindCode = false;
  bool hasDirectiveBehindImport = false;
};

} // namespace ipp::lexer
