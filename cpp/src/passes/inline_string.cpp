#include "passes/inline_string.h"

namespace c6502::passes::inline_string {

namespace c99 = ::c6502::c99_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool is_marker(std::string_view marker) {
  return marker == kInlineStringMarker || marker == kSelfContainedMarker ||
         marker == kInferredMarker;
}

bool is_value_marker(std::string_view marker) {
  return marker == kValueMarker || marker == kValueSelfMarker;
}

bool names_arrival(std::string_view marker) {
  return !marker.empty() && !is_marker(marker) && !is_value_marker(marker);
}

bool is_register(const std::optional<std::string>& reg) {
  return reg.has_value() && *reg == kInlineStringRegister;
}

std::optional<std::size_t> param_index(const c99::Type_function_decl& fn) {
  for (std::size_t i = 0; i < fn.param_registers.size(); ++i) {
    if (is_marker(fn.param_registers[i])) {
      return i;
    }
  }
  return std::nullopt;
}

OrderedMap<std::string, std::size_t> param_indexes(const c99::Program& prog) {
  OrderedMap<std::string, std::size_t> out;
  for (const auto& d : prog.declaration) {
    if (const auto* fd = std::get_if<c99::FunctionDecl>(&d)) {
      if (const auto i = param_index(*fd->function_decl)) {
        out.insert_or_assign(fd->function_decl->name, *i);
      }
    }
  }
  return out;
}

bool is_lifted_literal(std::string_view name) { return name.starts_with("str@"); }

std::optional<std::string> literal_argument(const c99::Type_exp& arg) {
  const c99::Type_exp* e = &arg;
  while (const auto* cast = as<c99::Cast>(*e)) {
    if (!isa<c99::Pointer>(cast->target_type) && !isa<c99::Const>(cast->target_type)) {
      return std::nullopt;
    }
    e = &*cast->exp;
  }
  if (const auto* addr = as<c99::AddressOf>(*e)) {
    e = &*addr->exp;
  }
  if (const auto* var = as<c99::Var>(*e); var != nullptr && is_lifted_literal(var->name)) {
    return var->name;
  }
  return std::nullopt;
}

bool is_parameter_type(const c99::Type_data_type& t) {
  const c99::Type_data_type* cur = &t;
  while (const auto* c = as<c99::Const>(*cur)) {
    cur = &*c->referenced_type;
  }
  const auto* p = as<c99::Pointer>(*cur);
  if (p == nullptr) {
    return false;
  }
  bool is_const = false;
  const c99::Type_data_type* base = &*p->referenced_type;
  while (true) {
    if (const auto* c = as<c99::Const>(*base)) {
      is_const = true;
      base = &*c->referenced_type;
    } else if (const auto* v = as<c99::Volatile>(*base)) {
      base = &*v->referenced_type;
    } else {
      break;
    }
  }
  return is_const && isa<c99::Char, c99::SChar, c99::UChar>(*base);
}

}  // namespace c6502::passes::inline_string
