#include "passes/y_peephole.h"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <map>
#include <optional>
#include <string_view>
#include <utility>

namespace c6502::passes {

namespace {

enum class LineKind {
  kBlank,
  kComment,
  kLabel,
  kDirective,
  kLdyImm,
  kIny,
  kDey,
  kYClobber,
  kBranch,
  kJump,
  kReturn,
  kOther
};

bool is_space(char c) {
  return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f' ||
         (c >= '\x1c' && c <= '\x1f');
}

std::string_view strip(std::string_view s) {
  while (!s.empty() && is_space(s.front())) {
    s.remove_prefix(1);
  }
  while (!s.empty() && is_space(s.back())) {
    s.remove_suffix(1);
  }
  return s;
}

std::pair<std::string_view, std::string_view> split_first(std::string_view stripped) {
  std::size_t i = 0;
  while (i < stripped.size() && !is_space(stripped[i])) {
    ++i;
  }
  std::string_view head = stripped.substr(0, i);
  std::string_view rest = stripped.substr(i);
  while (!rest.empty() && is_space(rest.front())) {
    rest.remove_prefix(1);
  }
  return {head, rest};
}

std::string upper(std::string_view s) {
  std::string out(s);
  for (char& c : out) {
    if (c >= 'a' && c <= 'z') {
      c = static_cast<char>(c - 'a' + 'A');
    }
  }
  return out;
}

bool is_directive(std::string_view op) {
  for (std::string_view d : {"SUBROUTINE", "DC.B", "DC.W", "DC.L", "DS.B", "DS.W", "DS.L", "EQU",
                             "ORG", "PROCESSOR"}) {
    if (op == d) {
      return true;
    }
  }
  return false;
}

bool is_branch(std::string_view op) {
  for (std::string_view b : {"BCC", "BCS", "BEQ", "BNE", "BMI", "BPL", "BVC", "BVS"}) {
    if (op == b) {
      return true;
    }
  }
  return false;
}

LineKind classify(std::string_view line) {
  if (line.empty()) {
    return LineKind::kBlank;
  }
  const std::string_view stripped = strip(line);
  if (stripped.empty()) {
    return LineKind::kBlank;
  }
  if (stripped.front() == ';') {
    return LineKind::kComment;
  }
  if (stripped.back() == ':') {
    return LineKind::kLabel;
  }
  const auto [head, rest] = split_first(stripped);
  const std::string opcode = upper(head);
  if (is_directive(opcode)) {
    return LineKind::kDirective;
  }
  if (opcode == "LDY") {
    if (!rest.empty() && rest.front() == '#' && rest.substr(0, 2) != "#<" &&
        rest.substr(0, 2) != "#>") {
      return LineKind::kLdyImm;
    }
    return LineKind::kYClobber;
  }
  if (opcode == "INY") {
    return LineKind::kIny;
  }
  if (opcode == "DEY") {
    return LineKind::kDey;
  }
  if (opcode == "JSR" || opcode == "TAY") {
    return LineKind::kYClobber;
  }
  if (is_branch(opcode)) {
    return LineKind::kBranch;
  }
  if (opcode == "JMP") {
    return LineKind::kJump;
  }
  if (opcode == "RTS" || opcode == "RTI") {
    return LineKind::kReturn;
  }
  return LineKind::kOther;
}

int ldy_imm_value(std::string_view line) {
  const std::string_view operand = strip(split_first(strip(line)).second);
  std::string_view body = operand.substr(1);
  int base = 10;
  if (!body.empty() && body.front() == '$') {
    body.remove_prefix(1);
    base = 16;
  }
  return std::stoi(std::string(body), nullptr, base);
}

// Returns the operand of an instruction or directive line, without a
// trailing comment.
std::string_view operand_of(std::string_view line) {
  std::string_view operand = split_first(strip(line)).second;
  if (const std::size_t semi = operand.find(';'); semi != std::string_view::npos) {
    operand = operand.substr(0, semi);
  }
  return strip(operand);
}

std::string_view label_name(std::string_view line) {
  const std::string_view stripped = strip(line);
  return stripped.substr(0, stripped.size() - 1);
}

bool is_name_char(char c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
         c == '_' || c == '@' || c == '.';
}

// Returns each `.` label of the function in `lines[begin..end)`, mapped
// to whether the walk follows Y into it, which it does when the label is
// defined once and only branches and `JMP`s above it name. A label that
// a jump table, a `#<` operand, or a backward branch names maps to
// false.
std::map<std::string, bool, std::less<>> followed_labels(const std::vector<std::string>& lines,
                                                         std::size_t begin, std::size_t end) {
  std::map<std::string, std::size_t, std::less<>> defined_at;
  std::map<std::string, bool, std::less<>> followed;
  for (std::size_t i = begin; i < end; ++i) {
    if (classify(lines[i]) == LineKind::kLabel) {
      const std::string name(label_name(lines[i]));
      if (name.starts_with('.')) {
        followed[name] = !defined_at.contains(name);
        defined_at[name] = i;
      }
    }
  }
  for (std::size_t i = begin; i < end; ++i) {
    const LineKind kind = classify(lines[i]);
    if (kind == LineKind::kBlank || kind == LineKind::kComment || kind == LineKind::kLabel) {
      continue;
    }
    const std::string_view operand = operand_of(lines[i]);
    const bool edge = kind == LineKind::kBranch || kind == LineKind::kJump;
    for (std::size_t k = 0; k < operand.size();) {
      if (!is_name_char(operand[k])) {
        ++k;
        continue;
      }
      std::size_t e = k;
      while (e < operand.size() && is_name_char(operand[e])) {
        ++e;
      }
      const std::string_view name = operand.substr(k, e - k);
      if (auto it = followed.find(name); it != followed.end()) {
        if (!(edge && name == operand && i < defined_at.at(it->first))) {
          it->second = false;
        }
      }
      k = e;
    }
  }
  return followed;
}

// Returns whether code after the instruction at `lines[i]` may read the
// N and Z it sets. The walk goes forward through labels and through the
// instructions that leave N and Z, and stops at the first instruction
// that sets both. It follows a `JMP` to a label that the function in
// `lines[begin..end)` defines once, a few times over. A call counts as
// setting N and Z, since no callee reads them as it starts
// (passes/CLAUDE.md). A branch, any other jump, a return, and anything
// else the walk doesn't know count as reading them, so `LDY #0; BNE` and
// an `LDY #k` before the `RTS` of a function that promises N and Z keep
// their load.
bool nz_may_be_read(const std::vector<std::string>& lines, std::size_t i, std::size_t begin,
                    std::size_t end) {
  static constexpr std::string_view kKeep[] = {"STA", "STX", "STY", "CLC", "SEC", "CLV", "CLD",
                                               "SED", "CLI", "SEI", "NOP", "PHA", "TXS"};
  static constexpr std::string_view kSet[] = {
      "LDA", "LDX", "TAX", "TAY", "TXA", "TYA", "TSX", "INX", "INY", "DEX", "DEY", "INC",
      "DEC", "ADC", "SBC", "AND", "ORA", "EOR", "CMP", "CPX", "CPY", "ASL", "LSR", "ROL",
      "ROR", "PLA", "PLP", "BIT"};
  int jumps = 8;
  for (std::size_t j = i + 1; j < lines.size(); ++j) {
    const LineKind kind = classify(lines[j]);
    if (kind == LineKind::kBlank || kind == LineKind::kComment || kind == LineKind::kLabel) {
      continue;
    }
    if (kind == LineKind::kJump && jumps-- > 0) {
      const std::string_view target = operand_of(lines[j]);
      std::size_t at = end;
      int defined = 0;
      for (std::size_t k = begin; k < end; ++k) {
        if (classify(lines[k]) == LineKind::kLabel && label_name(lines[k]) == target) {
          at = k;
          ++defined;
        }
      }
      if (defined != 1) {
        return true;
      }
      j = at;
      continue;
    }
    const std::string opcode = upper(split_first(strip(lines[j])).first);
    if (kind == LineKind::kLdyImm) {
      // This walk keeps that `LDY #k` too when its flags may be read, and
      // otherwise no code reads N and Z before they are set again.
      return false;
    }
    if (kind == LineKind::kIny || kind == LineKind::kDey || kind == LineKind::kYClobber) {
      return false;
    }
    if (kind != LineKind::kOther) {
      return true;
    }
    if (std::find(std::begin(kSet), std::end(kSet), opcode) != std::end(kSet)) {
      return false;
    }
    if (std::find(std::begin(kKeep), std::end(kKeep), opcode) == std::end(kKeep)) {
      return true;
    }
  }
  return false;
}

// The value of Y, from 0 to 255, or none when it's unknown.
using YState = std::optional<int>;

// What the ways into a followed label carry, so far.
struct Ways {
  bool any = false;
  YState y;
};

void add_way(Ways& ways, const YState& y) {
  ways.y = !ways.any || ways.y == y ? y : std::nullopt;
  ways.any = true;
}

}  // namespace

std::vector<std::string> apply_y_peephole(const std::vector<std::string>& lines) {
  std::vector<std::string> out;
  out.reserve(lines.size());
  std::size_t scope_begin = 0;
  std::size_t scope_end = 0;
  std::map<std::string, bool, std::less<>> followed;
  std::map<std::string, Ways, std::less<>> ways;
  YState y;
  // Whether the line before falls through into this one. It's false
  // from a `JMP`, `RTS`, or `RTI` to the next label, and a branch in
  // that stretch adds no way into a label.
  bool reached = true;
  for (std::size_t i = 0; i < lines.size(); ++i) {
    const std::string& line = lines[i];
    if (i == scope_end) {
      scope_begin = i;
      scope_end = i + 1;
      while (scope_end < lines.size() &&
             !(classify(lines[scope_end]) == LineKind::kDirective &&
               upper(split_first(strip(lines[scope_end])).first) == "SUBROUTINE")) {
        ++scope_end;
      }
      followed = followed_labels(lines, i, scope_end);
      ways.clear();
    }
    switch (classify(line)) {
      case LineKind::kLabel: {
        const std::string_view name = label_name(line);
        const auto it = followed.find(name);
        if (it != followed.end() && it->second) {
          Ways in = ways[std::string(name)];
          if (reached) {
            add_way(in, y);
          }
          y = in.y;
        } else {
          y.reset();
        }
        reached = true;
        out.push_back(line);
        break;
      }
      case LineKind::kBranch:
      case LineKind::kJump: {
        const std::string_view target = operand_of(line);
        if (reached && followed.contains(target)) {
          add_way(ways[std::string(target)], y);
        }
        if (classify(line) == LineKind::kJump) {
          reached = false;
        }
        out.push_back(line);
        break;
      }
      case LineKind::kReturn:
        reached = false;
        out.push_back(line);
        break;
      case LineKind::kBlank:
      case LineKind::kComment:
      case LineKind::kDirective:
      case LineKind::kOther:
        out.push_back(line);
        break;
      case LineKind::kLdyImm: {
        const int imm = ldy_imm_value(line);
        if (y && imm == *y && !nz_may_be_read(lines, i, scope_begin, scope_end)) {
          break;
        }
        if (y && imm == ((*y + 1) & 0xFF)) {
          out.emplace_back("   INY");
          y = imm;
          break;
        }
        if (y && imm == ((*y - 1) & 0xFF)) {
          out.emplace_back("   DEY");
          y = imm;
          break;
        }
        out.push_back(line);
        y = imm;
        break;
      }
      case LineKind::kIny:
        out.push_back(line);
        if (y) {
          y = (*y + 1) & 0xFF;
        }
        break;
      case LineKind::kDey:
        out.push_back(line);
        if (y) {
          y = (*y - 1) & 0xFF;
        }
        break;
      case LineKind::kYClobber:
        out.push_back(line);
        y.reset();
        break;
    }
  }
  return out;
}

}  // namespace c6502::passes
