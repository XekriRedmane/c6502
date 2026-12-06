#pragma once

#include <optional>
#include <string>
#include <vector>

#include "c99_ast.h"
#include "passes/type_checking.h"
#include "tac_ast.h"

namespace c6502::passes::split_tables {

// Returns the static initializer that lays `planes` down one after
// another. Each cell is an integer byte (a `ValueTree` of kind `kInt`)
// or the `AddressByteInit` of one byte of a link-time address (kind
// `kTacInit`). A run of integer bytes becomes one `StringInit`, which
// `asm_emit` writes as one `DC.B` line of hex bytes.
std::vector<tac_ast::Type_static_init> plane_init(const std::vector<std::vector<ValueTree>>& planes);

// Returns the byte width of the scalar type `t`, or none for any other
// type. A `_BitInt(N)` takes ceil(N/8) bytes. The qualifiers aren't
// stripped, so a qualified type is none.
std::optional<int> width(const c99_ast::Type_data_type& t);

// Returns the name of the copy in byte planes of the table `table` with
// external linkage, `table@split`, which no C name can collide with.
std::string split_name(const std::string& table);

// A table with external linkage in C's layout, and the shape of its
// copy in byte planes.
struct SplitOf {
  std::string table;
  int width = 0;
  asdl::Int count = 0;
};

// Returns what `name` is the copy of, when it names a copy in byte
// planes that `apply_split_tables` declared or defined: a static named
// `table@split` of type `const unsigned char[width][count]`. Otherwise
// returns none.
std::optional<SplitOf> split_of(const std::string& name, const Symbol& sym);

}  // namespace c6502::passes::split_tables

namespace c6502::passes {

// Splits each qualifying table of `prog` into byte planes, rewrites
// its reads, and returns the program. `symbols` gives each name's c99
// type, and the split tables' entries are replaced. A table with
// external linkage keeps its entry, and its reads go to its copy in
// byte planes (`split_name`), which the unit defines in place of the
// table when it defines the table, and which gets an entry of its own.
// Without a table (null) the program comes back unchanged.
tac_ast::Program apply_split_tables(tac_ast::Program prog, SymbolTable* symbols);

}  // namespace c6502::passes
