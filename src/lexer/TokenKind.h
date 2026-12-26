#pragma once

namespace ipp::lexer {

/// The kind of a token.
///
/// `When` is not a keyword of spec 2.3 in the state `fe3eea1`; the word `when` has this kind of its own, and the parser
/// decides whether it may stand where an identifier stands (docs/fragen.md, S1).
///
/// Operators and punctuation have the names of their characters, not of a use, because one token can have several uses
/// (spec 2.9: `&`).
///
/// **Sources:** spec 2 (kinds of tokens), spec 2.2 (identifiers), spec 2.3 (the keywords, in the order of its table),
/// spec 2.4 (integer literals), spec 2.5 (floating-point literals), spec 2.6 (character literals), spec 2.7 (string
/// literals), spec 2.9 (operators and punctuation, in the order of its table), spec 2.10 (directive names, in the order
/// of its table), spec 12.3 (the path of an import); docs/fragen.md, S1 and S7; docs/entwurf.md, section 9 (token kinds
/// as `enum class`).
enum class TokenKind {
  Identifier,
  // Number literals. A floating-point literal has the same kind with and without the suffix `f`: whoever computes its
  // value reads its text, and the `f` is the last character there.
  IntegerLiteral,
  FloatingPointLiteral,
  // A character literal between two `'`.
  CharacterLiteral,
  // The four forms of a string literal. The prefix `u8` makes a kind of its own because it changes the type and where
  // the literal may stand (spec 2.7 and 8), a text block because its value is formed differently (spec 2.7).
  StringLiteral,
  Utf8StringLiteral,
  TextBlock,
  Utf8TextBlock,
  // The path of an import with its `<` and `>`, as in `import <std.ipp>`; everything between them is text.
  ImportPath,
  // Keywords of spec 2.3: declarations.
  Fn,
  Const,
  // Statements.
  Return,
  If,
  Else,
  While,
  For,
  Break,
  Continue,
  Goto,
  Defer,
  Switch,
  Case,
  Default,
  Yield,
  Match,
  // Values.
  True,
  False,
  Null,
  // Classes and objects.
  Class,
  New,
  Delete,
  This,
  With,
  As,
  Extends,
  Implements,
  Interface,
  Abstract,
  Final,
  Override,
  Super,
  Static,
  UnsafeStatic,
  Unsynced,
  // Casts and type tests.
  Cast,
  UnsafeCast,
  Instanceof,
  // Modules.
  Import,
  Export,
  Protected,
  From,
  // Functions and threads.
  Ref,
  Lambda,
  Synchronized,
  Volatile,
  Threadlocker,
  // Generics.
  PrimitiveType,
  PrimitiveNum,
  // Native libraries.
  DllPath,
  ImportFrom,
  // Types.
  I8,
  I16,
  I32,
  I64,
  U8,
  U16,
  U32,
  U64,
  F32,
  F64,
  Chr,
  Bool,
  Str,
  // The word `when` (docs/fragen.md, S1).
  When,
  // Operators and punctuation of spec 2.9: arithmetic.
  Plus,
  Minus,
  Star,
  Slash,
  Percent,
  PlusPlus,
  MinusMinus,
  // Comparison.
  EqualEqual,
  ExclamationEqual,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  // Logic.
  AmpersandAmpersand,
  PipePipe,
  Exclamation,
  // Bit operations.
  Ampersand,
  Pipe,
  Caret,
  Tilde,
  LessLess,
  LessLessLess,
  // Assignment.
  Equal,
  PlusEqual,
  MinusEqual,
  StarEqual,
  SlashEqual,
  AmpersandEqual,
  PipeEqual,
  CaretEqual,
  LessLessEqual,
  LessLessLessEqual,
  // Pointers.
  At,
  Arrow,
  // Punctuation.
  LeftParenthesis,
  RightParenthesis,
  LeftBrace,
  RightBrace,
  LeftBracket,
  RightBracket,
  Comma,
  Semicolon,
  FullStop,
  Colon,
  // Conditional operator, variable type lists, index in an array pattern.
  QuestionMark,
  Ellipsis,
  Dollar,
  // Directive names of spec 2.10; the name `Directive…` keeps them apart from the keywords `else`, `case`, `default`.
  DirectiveDefine,
  DirectiveUndef,
  DirectiveIfdef,
  DirectiveIfndef,
  DirectiveElse,
  DirectiveEndif,
  DirectiveSwitchStart,
  DirectiveCase,
  DirectiveDefault,
  DirectiveSwitchEnd,
  DirectiveError,
  // After the last token of a module; its start and end are the end of the module text.
  EndOfFile,
};

} // namespace ipp::lexer
