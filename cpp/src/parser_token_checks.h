// The checks of the lexer and recognizer on the recorded
// `parse_tokens`, the tokens the parser's lexer gives the LALR parser
// for a source and how the parse ends, and `tokenize`, what the C lexer
// gives. Each is a stage call with a signature for `check-captures`,
// appended to those of the front end (passes/front_stage.h).
#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "passes/stage_registry.h"

namespace c6502::parser_token_checks {

// Returns the signatures of `parse_tokens` and `tokenize`.
std::vector<passes::StageSignature> signatures();

// Returns the result a `parse_tokens` record holds for `source`, as the
// JSON text `[tokens, outcome]`, with the identifiers at the positions
// `lex_typedefs` taken as typedef names in scope when they were lexed,
// and the lookaheads at the positions `retype_typedefs` taken as
// typedef names in scope when a `for` statement ended. A record whose
// parse failed in an action of the parser has `fed`, the number of
// tokens shifted before it, which is what the check runs to.
std::string parse_tokens(std::string_view source, const std::vector<int>& lex_typedefs,
                         const std::vector<int>& retype_typedefs, long long action_fed = -1);

// Returns the result of a `tokenize` record for `source`, the JSON text
// of the tokens, or throws its LexError.
std::string tokenize_json(std::string_view source);

// Returns `s` as a JSON string (json.h's `quote`).
std::string json_string(std::string_view s);

}  // namespace c6502::parser_token_checks
