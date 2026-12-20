// The subset of GNU ld's script language that `c6502cpp compile -T
// script.ld` reads, and `read_script`, which reads a script's file. The
// comment at the top of link_script.cpp describes the subset.
#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "asdl/runtime.h"
#include "ordered_map.h"

namespace c6502::passes::link_script {

// An expression of a script, of the kind `kind` gives. The values are
// held in 128 bits, and a number or a result that doesn't fit throws
// `InternalError`.
struct Expr {
  enum class Kind { Num, Sym, Dot, Unary, Binary, Call };
  Kind kind = Kind::Num;
  asdl::Int value = 0;
  std::string name;
  // `-` or `~` for a `Unary`, and `+ - * / & | ^ << >>` for a `Binary`.
  std::string op;
  // `ALIGN`, `ORIGIN`, `LENGTH`, `ADDR`, `LOADADDR`, or `SIZEOF`.
  std::string fn;
  // A `Unary`'s operand as the one element, a `Binary`'s left and right
  // operands as the two, and a `Call`'s arguments in order. The region
  // and section functions take a name, as a `Sym`.
  std::vector<Expr> args;

  bool operator==(const Expr&) const = default;
};

struct Region {
  std::string name;
  asdl::Int origin = 0;
  asdl::Int length = 0;

  asdl::Int end() const { return origin + length; }
  bool operator==(const Region&) const = default;
};

// `symbol = expr;`. `symbol` is `.` for a location assignment. `. += n;` and `sym -= n;` are held as `. = . + n` and
// `sym = sym - n`.
struct Assign {
  std::string symbol;
  Expr expr;

  bool operator==(const Assign&) const = default;
};

// `file(pattern ...)`, or `KEEP(file(pattern ...))`.
// `file` is `*` for every input file, or a pattern for the input file's
// name without its directory, such as `zstring.asm`.
struct Input {
  std::vector<std::string> patterns;
  std::string file = "*";

  bool operator==(const Input&) const = default;
};

// An item inside an output section's braces: an `Assign` or an `Input`.
using Content = std::variant<Assign, Input>;

// A member of an `OVERLAY` statement: the statement's number among the
// script's `OVERLAY`s, in the order they begin, the member's number
// within it, and the member's name.
struct MemberRef {
  int overlay = 0;
  int member = 0;
  std::string name;

  bool operator==(const MemberRef&) const = default;
};

// The members of the `OVERLAY` statements that hold a statement, from
// the outermost.
using Residence = std::vector<MemberRef>;

// Returns whether sections in `a` and `b` are never in memory together:
// they lie in different members of one `OVERLAY`.
bool exclusive(const Residence& a, const Residence& b);

// Returns whether a section in `b` is in memory whenever one in `a` is:
// `b`'s members are the first members of `a`'s, or all of them.
bool resident_with(const Residence& a, const Residence& b);

// Returns the members that `a` and `b` both start with, which are in
// memory whenever a section in either is.
Residence common(const Residence& a, const Residence& b);

// An output section. `address` is the expression after the name, `at` that of `AT(...)`,
// and `align` that of `ALIGN(...)`, each absent when the script gives
// none. `reorder` is false for `(NOREORDER)`, which keeps the section's
// functions in the script's order (link_layout's `fall_through`).
// `region` is the region after `>`, and `load_region` the one after
// `AT>`. `residence` gives the `OVERLAY` members the section is in.
struct OutputSection {
  std::string name;
  std::optional<Expr> address;
  bool noload = false;
  bool reorder = true;
  std::optional<Expr> at;
  std::optional<Expr> align;
  std::vector<Content> contents;
  std::optional<std::string> region;
  std::optional<std::string> load_region;
  Residence residence;

  bool operator==(const OutputSection&) const = default;
};

// Where an `OVERLAY` statement begins, where each of its members begins,
// and where it ends, among the statements of `SECTIONS`. The statements
// between two adjacent marks are all in the same members. `member` is
// the member that begins, for a `Member` mark.
struct OverlayMark {
  enum class Kind { Begin, Member, End };
  Kind kind = Kind::Begin;
  MemberRef member;

  bool operator==(const OverlayMark&) const = default;
};

// A statement of `SECTIONS`: an `Assign`, an `OutputSection`, or an
// `OverlayMark`.
using Statement = std::variant<Assign, OutputSection, OverlayMark>;

// A parsed script: the regions by name, in the order `MEMORY` gives
// them, and the statements of `SECTIONS` in order.
struct Script {
  OrderedMap<std::string, Region> regions;
  std::vector<Statement> statements;

  std::vector<const OutputSection*> output_sections() const;
};

// Parses the linker script `text`, in UTF-8. Throws
// `CompileError("ScriptError", ...)` for anything outside the subset, an
// unknown region, a section listed twice, and an `OVERLAY` without
// members or with two of one name.
Script parse_script(std::string_view text);

// Returns the name of the encoding `read_script` reads a file in:
// "utf-8" when `PYTHONUTF8=1`, and otherwise the ANSI code page on
// Windows and the locale's codeset elsewhere ("utf-8" for the C and
// POSIX locales).
std::string locale_encoding();

// Returns the parsed linker script at `path`, read in
// `locale_encoding()` with universal newlines. Throws
// `CompileError("LinkError", ...)` with the message `<path>: <reason>`
// for a file that can't be read or decoded
// or a script `parse_script` rejects.
Script read_script(const std::string& path);

}  // namespace c6502::passes::link_script
