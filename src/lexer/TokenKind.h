#pragma once

namespace ipp::lexer {

/// The kind of a token.
///
/// Task M1.1 builds identifiers and keywords; the kinds of literals, operators, punctuation and directive names follow
/// in tasks M1.2 to M1.4 (work plan, stage M1). `When` is not a keyword of spec 2.3 in the state `fe3eea1`; until
/// question S1 is in the spec, the word `when` gets this kind of its own, and the parser decides whether it may stand
/// where an identifier stands.
///
/// **Sources:** spec 2 (kinds of tokens), spec 2.2 (identifiers), spec 2.3 (the keywords, in the order of its table);
/// work plan, stage M1, *Offene Fragen*, S1; docs/entwurf.md, section 9 (token kinds as `enum class`).
enum class TokenKind {
  Identifier,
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
  // The word `when` (question S1).
  When,
  // After the last token of a module; its start and end are the end of the module text.
  EndOfFile,
};

} // namespace ipp::lexer
