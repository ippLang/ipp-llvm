#pragma once

namespace ipp::lexer {

/// The kind of a token.
///
/// Task M1.1 builds identifiers and keywords, task M1.2 the number literals; the kinds of the other literals,
/// operators, punctuation and directive names follow in tasks M1.3 and M1.4 (work plan, stage M1). `When` is not a
/// keyword of spec 2.3 in the state `fe3eea1`; until question S1 is in the spec, the word `when` gets this kind of its
/// own, and the parser decides whether it may stand where an identifier stands.
///
/// **Sources:** spec 2 (kinds of tokens), spec 2.2 (identifiers), spec 2.3 (the keywords, in the order of its table),
/// spec 2.4 (integer literals), spec 2.5 (floating-point literals); work plan, stage M1, *Offene Fragen*, S1;
/// docs/entwurf.md, section 9 (token kinds as `enum class`).
enum class TokenKind {
  Identifier,
  // Number literals. A floating-point literal has the same kind with and without the suffix `f`: whoever computes its
  // value reads its text, and the `f` is the last character there.
  IntegerLiteral,
  FloatingPointLiteral,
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
