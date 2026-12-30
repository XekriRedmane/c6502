#include "passes/type_checking_types.h"

#include "bit_precise.h"
#include "errors.h"

namespace c6502::passes::type_checking {

namespace ir = ::c6502::c99_ast;
using K = ir::Kind_data_type;

const Type& strip_quals(const Type& t) {
  const Type* p = &t;
  while (true) {
    if (const auto* c = std::get_if<ir::Const>(p)) {
      p = &*c->referenced_type;
    } else if (const auto* v = std::get_if<ir::Volatile>(p)) {
      p = &*v->referenced_type;
    } else {
      return *p;
    }
  }
}

bool is_integer_type(const Type& t) {
  switch (ir::kind(strip_quals(t))) {
    case K::Int:
    case K::Long:
    case K::LongLong:
    case K::UInt:
    case K::ULong:
    case K::ULongLong:
    case K::Char:
    case K::SChar:
    case K::UChar:
    case K::Bool:
    case K::Short:
    case K::UShort:
    case K::BitInt:
      return true;
    default:
      return false;
  }
}

bool is_floating_type(const Type& t) { return asdl::isa<ir::Float, ir::Double>(strip_quals(t)); }

bool is_pointer_type(const Type& t) { return asdl::isa<ir::Pointer>(strip_quals(t)); }

bool is_struct_or_union(const Type& t) {
  return asdl::isa<ir::Structure, ir::Union>(strip_quals(t));
}

bool is_array_type(const Type& t) { return asdl::isa<ir::Array>(strip_quals(t)); }

bool is_nullptr_type(const Type& t) { return asdl::isa<ir::NullptrT>(strip_quals(t)); }

bool is_void(const Type& t) { return asdl::isa<ir::Void>(strip_quals(t)); }

bool is_void_pointer(const Type& t) {
  const auto* p = std::get_if<ir::Pointer>(&strip_quals(t));
  return p != nullptr && asdl::isa<ir::Void>(strip_quals(*p->referenced_type));
}

std::string display_name(std::string_view name) {
  if (!name.empty() && name[0] == '@') {
    const std::size_t dot = name.find('.');
    if (dot != std::string_view::npos) {
      return std::string(name.substr(dot + 1));
    }
  }
  return std::string(name);
}

namespace {

constexpr std::string_view kAnonymousMember = "@anonymous";

}  // namespace

std::string anonymous_member_name(int n) {
  return std::string(kAnonymousMember) + std::to_string(n);
}

bool is_anonymous_member(std::string_view name) { return name.starts_with(kAnonymousMember); }

std::string member_name(const std::string& name) {
  return is_anonymous_member(name) ? "<anonymous>" : name;
}

namespace {

// Returns the type specifiers that name `t`, which has no qualifiers and
// isn't a pointer, an array, or a function.
std::string type_specifier(const Type& t) {
  switch (ir::kind(t)) {
    case K::Structure:
      return "struct " + display_name(std::get<ir::Structure>(t).tag);
    case K::Union:
      return "union " + display_name(std::get<ir::Union>(t).tag);
    case K::BitInt: {
      const auto& b = std::get<ir::BitInt>(t);
      return std::string(b.is_signed ? "" : "unsigned ") + "_BitInt(" +
             asdl::int_to_string(b.width) + ")";
    }
    case K::Char:
      return "char";
    case K::SChar:
      return "signed char";
    case K::UChar:
      return "unsigned char";
    case K::Bool:
      return "bool";
    case K::NullptrT:
      return "nullptr_t";
    case K::Short:
      return "short";
    case K::UShort:
      return "unsigned short";
    case K::Int:
      return "int";
    case K::UInt:
      return "unsigned int";
    case K::Long:
      return "long";
    case K::ULong:
      return "unsigned long";
    case K::LongLong:
      return "long long";
    case K::ULongLong:
      return "unsigned long long";
    case K::Float:
      return "float";
    case K::Double:
      return "double";
    case K::Void:
      return "void";
    default:
      throw InternalError("c_type: unknown type");
  }
}

// Returns the type name of `t` around `declarator`, the part of the
// abstract declarator that's already written. A declarator is written
// from the inside out, so for a pointer to an array of 3 ints, the calls
// get the declarators "", "(*)", and "(*)[3]", and the result is
// `int (*)[3]`. `quals` holds the qualifiers of the arrays that `t` is
// an element of, each followed by a space. They're written on the
// element type, since a qualifier of an array also qualifies its
// elements (C23 §6.7.4.1p10).
std::string type_name(const Type& t, std::string declarator, std::string quals) {
  const Type* bare = &t;
  while (true) {
    if (const auto* c = std::get_if<ir::Const>(bare)) {
      quals += "const ";
      bare = &*c->referenced_type;
    } else if (const auto* v = std::get_if<ir::Volatile>(bare)) {
      quals += "volatile ";
      bare = &*v->referenced_type;
    } else {
      break;
    }
  }
  if (const auto* p = std::get_if<ir::Pointer>(bare)) {
    if (declarator.empty() || declarator.starts_with('[')) {
      quals = quals.substr(0, quals.find_last_not_of(' ') + 1);
    }
    declarator = "*" + quals + declarator;
    if (asdl::isa<ir::Array, ir::FunType>(strip_quals(*p->referenced_type))) {
      declarator = "(" + declarator + ")";
    }
    return type_name(*p->referenced_type, std::move(declarator), "");
  }
  if (const auto* a = std::get_if<ir::Array>(bare)) {
    // The parser gives an array of unknown size the size 0.
    declarator += a->size == 0 ? "[]" : "[" + asdl::int_to_string(a->size) + "]";
    return type_name(*a->element_type, std::move(declarator), std::move(quals));
  }
  if (const auto* f = std::get_if<ir::FunType>(bare)) {
    std::string params;
    for (const Type& p : f->params) {
      params += (params.empty() ? "" : ", ") + c_type(p);
    }
    return type_name(*f->ret, declarator + "(" + (params.empty() ? "void" : params) + ")", "");
  }
  const bool spaced = !declarator.empty() && !declarator.starts_with('[');
  return quals + type_specifier(*bare) + (spaced ? " " : "") + declarator;
}

}  // namespace

std::string c_type(const Type& t) { return type_name(t, "", ""); }

int int_width(const Type& t) {
  const Type& s = strip_quals(t);
  switch (ir::kind(s)) {
    case K::BitInt:
      return static_cast<int>(bit_precise::storage_bytes(std::get<ir::BitInt>(s).width));
    case K::Char:
    case K::SChar:
    case K::UChar:
    case K::Bool:
      return 1;
    case K::Int:
    case K::UInt:
    case K::Short:
    case K::UShort:
      return 2;
    case K::Long:
    case K::ULong:
      return 4;
    case K::LongLong:
    case K::ULongLong:
      return 8;
    default:
      throw InternalError("int_width: not an integer object type: " + asdl::py_repr(s));
  }
}

int int_bits(const Type& t) {
  const Type& s = strip_quals(t);
  if (const auto* b = std::get_if<ir::BitInt>(&s)) {
    return static_cast<int>(b->width);
  }
  return 8 * int_width(s);
}

bool is_signed(const Type& t) {
  const Type& s = strip_quals(t);
  if (const auto* b = std::get_if<ir::BitInt>(&s)) {
    return b->is_signed;
  }
  return asdl::isa<ir::Int, ir::Long, ir::LongLong, ir::SChar, ir::Short>(s);
}

std::pair<int, int> rank(const Type& t) {
  switch (ir::kind(t)) {
    case K::BitInt:
      return {static_cast<int>(std::get<ir::BitInt>(t).width), 0};
    case K::Int:
    case K::UInt:
      return {16, 3};
    case K::Long:
    case K::ULong:
      return {32, 4};
    case K::LongLong:
    case K::ULongLong:
      return {64, 5};
    default:
      throw InternalError("rank: not a promoted integer type: " + asdl::py_repr(t));
  }
}

namespace {

Type unsigned_counterpart(const Type& t) {
  switch (ir::kind(t)) {
    case K::BitInt:
      return ir::BitInt{.width = std::get<ir::BitInt>(t).width, .is_signed = false};
    case K::Int:
    case K::UInt:
      return ir::UInt{};
    case K::Long:
    case K::ULong:
      return ir::ULong{};
    case K::LongLong:
    case K::ULongLong:
      return ir::ULongLong{};
    default:
      throw InternalError("unsigned_counterpart: not a promoted integer type: " +
                          asdl::py_repr(t));
  }
}

}  // namespace

Type promote_integer(const Type& t) {
  const Type& s = strip_quals(t);
  if (asdl::isa<ir::Char, ir::SChar, ir::UChar, ir::Bool, ir::Short>(s)) {
    return ir::Int{};
  }
  if (asdl::isa<ir::UShort>(s)) {
    return ir::UInt{};
  }
  return s;
}

asdl::Int coerce_int_to_type(asdl::Int value, const Type& t) {
  if (asdl::isa<ir::Bool>(strip_quals(t))) {
    return value != 0 ? 1 : 0;
  }
  const int width_bits = int_bits(t);
  const asdl::Int one = 1;
  const asdl::Int mask = (one << width_bits) - 1;
  asdl::Int raw = value & mask;
  if (is_signed(t) && (raw & (one << (width_bits - 1))) != 0) {
    raw -= one << width_bits;
  }
  return raw;
}

Type common_integer_type(const Type& a, const Type& b) {
  if (a == b) {
    return a;
  }
  const bool a_signed = is_signed(a);
  const bool b_signed = is_signed(b);
  if (a_signed == b_signed) {
    return rank(a) >= rank(b) ? a : b;
  }
  const Type& signed_t = a_signed ? a : b;
  const Type& unsigned_t = a_signed ? b : a;
  if (rank(unsigned_t) >= rank(signed_t)) {
    return unsigned_t;
  }
  if (int_bits(signed_t) - 1 >= int_bits(unsigned_t)) {
    return signed_t;
  }
  return unsigned_counterpart(signed_t);
}

Type common_type(const Type& a_in, const Type& b_in) {
  const Type& a = strip_quals(a_in);
  const Type& b = strip_quals(b_in);
  if (asdl::isa<ir::Double>(a) || asdl::isa<ir::Double>(b)) {
    return ir::Double{};
  }
  if (asdl::isa<ir::Float>(a) || asdl::isa<ir::Float>(b)) {
    return ir::Float{};
  }
  return common_integer_type(a, b);
}

}  // namespace c6502::passes::type_checking
