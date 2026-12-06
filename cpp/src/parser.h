// `parse`, which gives the c99 program of a C source, or throws the
// error for it.
//
// The parser is a recursive descent written by hand, which
// parser_descent.h describes. It reads the tokens through
// `TokenStream`, which feeds each one to a recognizer of Lark's table
// before the descent takes it, so a syntax error is Lark's error at
// Lark's token.
#pragma once

#include <string_view>

#include "c99_ast.h"

namespace c6502::parser {

// Returns the c99 program of `source`, which is UTF-8 text after the
// preprocessor, as parser.py's `parse` builds it. Throws what Python's
// `parse` raises: `ParserError` for a construct the grammar accepts and
// c6502 rejects, and for the syntax errors it rewords,
// `lark::UnexpectedToken` and `lark::UnexpectedCharacters` for the
// others, `lexer::LexError` for a malformed number, and a `CompileError`
// of type "NotImplementedError" for a variable-length array, a K&R
// parameter list, and `[static N]`.
c99_ast::Program parse(std::string_view source);

// The prefix of the name `parse` gives an inline definition (C23
// §6.7.5p7), `@inline.f` for the function `f`. The definition becomes a
// `static` function of that name, which provides no external definition
// of `f`, and a declaration of `f` without a body stays in its place.
// Identifier resolution sends each direct call of `f` to `@inline.f`,
// which the standard allows, while every other use of `f`, such as
// `&f`, names the external definition, since a function has one
// address. No identifier in a source can start with `@`.
inline constexpr std::string_view kInlinePrefix = "@inline.";

}  // namespace c6502::parser
