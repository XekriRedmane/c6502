# The parser's scopes and the lexer's lookahead

- The lexer reads one token ahead of the descent and pushes a scope at `{` and `for` and pops one at `}`, so a scope can already be gone, or a new one be there, when the descent finishes the construct before that token. A step that looks names up, such as the fold of a `static_assert`, runs before the descent takes the construct's last token. A test of such a step puts the construct last in a block, and directly before a `for`.
- The parser folds `sizeof`, `alignof`, and `static_assert` conditions itself, before identifier resolution, so a tag or size that's wrong in the parser gives a wrong constant without an error. A test of a scope rule checks the constant with `static_assert` and again with a runtime `sizeof`, which the type checker works out.
- A type in the AST names its tag as text. The parser gives a tag that hides one of an outer scope the name `@tagN.tag`, so that a type made outside, through a typedef, a member, or `typeof`, keeps its meaning inside.
- clang 20 gives the wrong size for a struct whose member holds another struct definition when both are in a parameter list. GCC 12 agrees with c6502 on that shape. GCC runs in WSL's Debian with `-m32 -std=gnu2x -fsyntax-only`, and it rejects a tag declared in the first clause of a `for`, which clang and c6502 accept.

Related: [[codebase/grammar-changes]], [[codebase/fuzzers]]
