#include <set>
#include <string>
#include <vector>

#include "builtin_functions.h"
#include "fp_arith.h"
#include "passes/designators.h"
#include "parser_walk.h"
#include "passes/type_checker.h"
#include "pyrepr.h"

namespace c6502::passes::type_checking {

namespace {

namespace ir = ::c6502::c99_ast;
using K = ir::Kind_data_type;
using E = ir::Kind_exp;
namespace ce = ::c6502::passes::constant_expression;

[[noreturn]] void fail(const std::string& message) { throw TypeCheckError(message); }

ValueTree tree_int(Int v) {
  ValueTree t;
  t.kind = ValueTree::Kind::kInt;
  t.integer = v;
  return t;
}

ValueTree tree_tuple(std::vector<ValueTree> items) {
  ValueTree t;
  t.kind = ValueTree::Kind::kTuple;
  t.items = std::move(items);
  return t;
}

ValueTree tree_address(AddressInit a) {
  ValueTree t;
  t.kind = ValueTree::Kind::kAddress;
  t.address = std::move(a);
  return t;
}

ValueTree tree_union(Int member, ValueTree value) {
  ValueTree t;
  t.kind = ValueTree::Kind::kUnion;
  t.member = member;
  t.items.push_back(std::move(value));
  return t;
}

const std::string& tag_of(const Type& t) {
  if (const auto* s = std::get_if<ir::Structure>(&t)) {
    return s->tag;
  }
  return std::get<ir::Union>(t).tag;
}

std::string struct_keyword(const Type& t) {
  return asdl::isa<ir::Union>(t) ? "union" : "struct";
}

std::string replace_all(std::string text, const std::string& from, const std::string& to) {
  if (from.empty()) {
    return text;
  }
  std::string out;
  std::size_t start = 0;
  while (true) {
    const std::size_t at = text.find(from, start);
    if (at == std::string::npos) {
      out.append(text, start, std::string::npos);
      return out;
    }
    out.append(text, start, at - start);
    out += to;
    start = at + from.size();
  }
}

std::size_t code_point_count(const std::string& s) { return pyrepr::code_points(s).size(); }

Int as_int(std::size_t n) { return Int(static_cast<long long>(n)); }

Int floating_bits_to_int(Int bits, bool single, const Type& target) {
  const auto truncated =
      single ? fp_arith::single_bits_to_int(bits) : fp_arith::double_bits_to_int(bits);
  if (!truncated) {
    const Int exponent_mask = single ? Int(0x7F800000) : Int(0x7FF0000000000000LL);
    const Int mantissa_mask = single ? Int(0x007FFFFF) : Int(0x000FFFFFFFFFFFFFLL);
    const bool nan = (bits & exponent_mask) == exponent_mask && (bits & mantissa_mask) != 0;
    fail(std::string("a constant initializer converts ") + (nan ? "a NaN" : "an infinity") +
         " to the integer type " + c_type(target) +
         ", which can't represent it (C99 §6.3.1.4p1, §6.6p4)");
  }
  if (const auto exact = truncated->exact()) {
    return *exact;
  }
  if (is_integer_type(target) && !asdl::isa<ir::Bool>(target)) {
    return truncated->wrapped(int_bits(target));
  }
  throw InternalError("a floating value too large for a 128-bit integer");
}

// Returns `value`, an address (`kAddress`) or the low byte of one (an
// `AddressByteInit`), converted to the scalar type `target`, which a
// static initializer such as `unsigned char lo = (unsigned
// char)(unsigned)&x;` makes. An address isn't null, so it converts to a
// `bool` as 1 (C99 §6.3.1.2). A pointer or a 16-bit integer holds the
// whole address, and an 8-bit integer its low byte, which the assembly
// writes as `DC.B <(x)`. Any other conversion is an error, since only the
// linker knows the address's value, and no `static_init` holds the
// converted value.
ValueTree converted_address(const ValueTree& value, const Type& target_type) {
  const Type& target = strip_quals(target_type);
  const bool whole = value.kind == ValueTree::Kind::kAddress;
  const bool integer = is_integer_type(target) && !asdl::isa<ir::Bool>(target);
  const Int bits = integer ? int_bits(target) : 0;
  if (whole && asdl::isa<ir::Bool>(target)) {
    return tree_int(1);
  }
  if (whole && (bits == 16 || !(is_integer_type(target) || is_floating_type(target)))) {
    return value;
  }
  if (bits == 8 && !whole) {
    return value;
  }
  if (bits == 8) {
    ValueTree t;
    t.kind = ValueTree::Kind::kTacInit;
    t.tac_init = tac_ast::AddressByteInit{
        .name = value.address.name, .offset = value.address.offset, .high = false};
    return t;
  }
  fail(std::string("a static initializer converts ") +
       (whole ? "an address" : "the low byte of an address") + " to " + c_type(target) +
       ", and c6502 can write an address in a static initializer only as a pointer, a 16-bit "
       "integer, or the low byte in an 8-bit integer, since the address is known only when the "
       "program is linked");
}

ValueTree coerce_tree(const ValueTree& value, const Type& source_type, const Type& target_type) {
  if (value.kind == ValueTree::Kind::kInt) {
    return tree_int(coerce_init_value(value.integer, source_type, target_type));
  }
  const Type& source = strip_quals(source_type);
  const Type& target = strip_quals(target_type);
  if (types_equal(source, target)) {
    return value;
  }
  if (value.kind == ValueTree::Kind::kAddress || value.kind == ValueTree::Kind::kTacInit) {
    return converted_address(value, target);
  }
  if (asdl::isa<ir::Bool>(target)) {
    return tree_int(1);
  }
  if (is_floating_type(target) || is_integer_type(target) || is_floating_type(source)) {
    throw InternalError("coerce_tree: an arithmetic conversion of a value tree that isn't an "
                        "integer");
  }
  return value;
}

class AddressConstant {
 public:
  AddressConstant(const std::string& name, const SymbolTable* symbols, const TypeTable* types)
      : name_(name), symbols_(symbols), types_(types) {}

  [[noreturn]] void failure(const std::string& why) const {
    fail("initializer for static-storage object " + pyrepr::string(name_) + " " + why);
  }

  Int constant(const Exp& index) const {
    try {
      return ce::evaluate_integer_constant_expression(index).first;
    } catch (const ce::ConstantExpressionError& e) {
      failure(std::string("is not a constant expression: ") + e.what());
    }
  }

  Int pointee_size(const std::optional<Type>& t) const {
    if (!t) {
      throw InternalError("the pointer of an address constant has no type");
    }
    const auto* p = std::get_if<ir::Pointer>(&strip_quals(*t));
    if (p == nullptr) {
      throw InternalError("the pointer of an address constant isn't a pointer: " +
                          asdl::py_repr(*t));
    }
    return sizeof_type(*p->referenced_type, types_);
  }

  Int member_offset(const Type& type, const std::string& member) const {
    const Type& t = strip_quals(type);
    if (!asdl::isa<ir::Structure, ir::Union>(t)) {
      throw InternalError("member_offset: not a struct or union: " + asdl::py_repr(t));
    }
    const StructLayout* layout = types_ != nullptr ? types_->find(tag_of(t)) : nullptr;
    if (layout == nullptr) {
      failure("takes the address of a member of " + asdl::py_repr(t));
    }
    for (const MemberInfo& m : layout->members) {
      if (m.name == member) {
        return m.byte_offset;
      }
    }
    failure("names no member " + pyrepr::string(member) + " of " + asdl::py_repr(t));
  }

  AddressInit lvalue(const Exp& e) const {
    switch (ir::kind(e)) {
      case E::Var:
      case E::CompoundLiteral: {
        const bool literal = asdl::isa<ir::CompoundLiteral>(e);
        const std::string& target =
            literal ? std::get<ir::CompoundLiteral>(e).name : std::get<ir::Var>(e).name;
        if (symbols_ != nullptr) {
          const Symbol* sym = symbols_->find(target);
          if (sym == nullptr) {
            failure("references undeclared identifier " + pyrepr::string(target));
          }
          if (!std::holds_alternative<StaticAttr>(sym->attrs) &&
              !std::holds_alternative<FunAttr>(sym->attrs)) {
            const std::string what =
                literal ? "a compound literal inside a function" : pyrepr::string(target);
            failure("takes the address of " + what +
                    ", which doesn't have static storage duration");
          }
        }
        return AddressInit{.name = target, .offset = 0};
      }
      case E::Subscript: {
        const auto& s = std::get<ir::Subscript>(e);
        const AddressInit base = pointer(*s.array);
        const Int step = constant(*s.index) * pointee_size(data_type_of(*s.array));
        return AddressInit{.name = base.name, .offset = base.offset + step};
      }
      case E::Dot: {
        const auto& d = std::get<ir::Dot>(e);
        const AddressInit base = lvalue(*d.operand);
        const std::optional<Type>& t = data_type_of(*d.operand);
        if (!t) {
          throw InternalError("the operand of `.` in an address constant has no type");
        }
        return AddressInit{.name = base.name, .offset = base.offset + member_offset(*t, d.member)};
      }
      case E::Arrow: {
        const auto& a = std::get<ir::Arrow>(e);
        const AddressInit base = pointer(*a.operand);
        const std::optional<Type>& t = data_type_of(*a.operand);
        const auto* p = t ? std::get_if<ir::Pointer>(&strip_quals(*t)) : nullptr;
        if (p == nullptr) {
          throw InternalError("the operand of `->` in an address constant isn't a pointer");
        }
        return AddressInit{.name = base.name,
                           .offset = base.offset + member_offset(*p->referenced_type, a.member)};
      }
      case E::Dereference:
        return pointer(*std::get<ir::Dereference>(e).exp);
      default:
        failure("takes the address of a non-constant lvalue " + asdl::py_repr(e));
    }
  }

  AddressInit pointer(const Exp& e) const {
    switch (ir::kind(e)) {
      case E::AddressOf:
        return lvalue(*std::get<ir::AddressOf>(e).exp);
      case E::Cast: {
        const Exp& inner = *std::get<ir::Cast>(e).exp;
        const std::optional<Type>& t = data_type_of(inner);
        if (t && is_pointer_type(*t)) {
          return pointer(inner);
        }
        break;
      }
      case E::Binary: {
        const auto& b = std::get<ir::Binary>(e);
        const bool add = asdl::isa<ir::Add>(b.op);
        if (!add && !asdl::isa<ir::Subtract>(b.op)) {
          break;
        }
        const std::optional<Type>& tl = data_type_of(*b.left);
        const std::optional<Type>& tr = data_type_of(*b.right);
        const Exp* ptr = nullptr;
        const Exp* k = nullptr;
        if (tl && is_pointer_type(*tl)) {
          ptr = &*b.left;
          k = &*b.right;
        } else if (add && tr && is_pointer_type(*tr)) {
          ptr = &*b.right;
          k = &*b.left;
        } else {
          failure("is not an address constant: " + asdl::py_repr(e));
        }
        const std::optional<Type>& tk = data_type_of(*k);
        if (!tk || !is_integer_type(*tk)) {
          failure("is not an address constant: " + asdl::py_repr(e));
        }
        Int step = constant(*k) * pointee_size(data_type_of(*ptr));
        if (!add) {
          step = -step;
        }
        const AddressInit base = pointer(*ptr);
        return AddressInit{.name = base.name, .offset = base.offset + step};
      }
      default:
        break;
    }
    failure("is not an address constant: " + asdl::py_repr(e));
  }

 private:
  const std::string& name_;
  const SymbolTable* symbols_;
  const TypeTable* types_;
};

class NullBasedOffset {
 public:
  explicit NullBasedOffset(const TypeTable* types) : types_(types) {}

  static std::optional<Int> constant(const Exp& e) {
    try {
      return ce::evaluate_integer_constant_expression(e).first;
    } catch (const ce::ConstantExpressionError&) {
      return std::nullopt;
    }
  }

  std::optional<Int> member_offset(const std::optional<Type>& type,
                                   const std::string& member) const {
    if (!type) {
      return std::nullopt;
    }
    const Type& t = strip_quals(*type);
    if (!asdl::isa<ir::Structure, ir::Union>(t) || types_ == nullptr) {
      return std::nullopt;
    }
    const StructLayout* layout = types_->find(tag_of(t));
    if (layout == nullptr) {
      return std::nullopt;
    }
    for (const MemberInfo& m : layout->members) {
      if (m.name == member) {
        return m.byte_offset;
      }
    }
    return std::nullopt;
  }

  static std::optional<Type> pointee(const std::optional<Type>& t) {
    if (!t) {
      throw InternalError("the pointer of an address constant has no type");
    }
    const auto* p = std::get_if<ir::Pointer>(&strip_quals(*t));
    if (p == nullptr) {
      throw InternalError("the pointer of an address constant isn't a pointer: " +
                          asdl::py_repr(*t));
    }
    return *p->referenced_type;
  }

  std::optional<Int> pointer(const Exp& e) const {
    if (const auto* c = std::get_if<ir::Cast>(&e)) {
      const std::optional<Type>& inner_t = data_type_of(*c->exp);
      if (is_pointer_type(c->target_type) && inner_t) {
        if (is_pointer_type(*inner_t)) {
          return pointer(*c->exp);
        }
        if (is_integer_type(*inner_t)) {
          const auto k = constant(*c->exp);
          return k && *k == Int(0) ? std::optional<Int>(Int(0)) : std::nullopt;
        }
      }
      return std::nullopt;
    }
    if (const auto* a = std::get_if<ir::AddressOf>(&e)) {
      return lvalue(*a->exp);
    }
    return std::nullopt;
  }

  std::optional<Int> lvalue(const Exp& e) const {
    std::optional<Int> base;
    std::optional<Int> offset;
    switch (ir::kind(e)) {
      case E::Arrow: {
        const auto& a = std::get<ir::Arrow>(e);
        base = pointer(*a.operand);
        if (!base) {
          return std::nullopt;
        }
        offset = member_offset(pointee(data_type_of(*a.operand)), a.member);
        break;
      }
      case E::Dot: {
        const auto& d = std::get<ir::Dot>(e);
        base = lvalue(*d.operand);
        if (!base) {
          return std::nullopt;
        }
        offset = member_offset(data_type_of(*d.operand), d.member);
        break;
      }
      case E::Subscript: {
        const auto& s = std::get<ir::Subscript>(e);
        base = pointer(*s.array);
        const auto k = constant(*s.index);
        if (!base || !k) {
          return std::nullopt;
        }
        offset = *k * sizeof_type(*pointee(data_type_of(*s.array)), types_);
        break;
      }
      case E::Dereference:
        return pointer(*std::get<ir::Dereference>(e).exp);
      default:
        return std::nullopt;
    }
    if (!offset) {
      return std::nullopt;
    }
    return *base + *offset;
  }

 private:
  const TypeTable* types_;
};

bool is_fp(const std::optional<Type>& t) {
  return t && asdl::isa<ir::Float, ir::Double>(strip_quals(*t));
}

using FpFold = Int (*)(Int, Int);
const FpFold* fp_folds(const ir::Type_binary_operator& op) {
  static const FpFold kAdd[2] = {&fp_arith::single_add, &fp_arith::double_add};
  static const FpFold kSub[2] = {&fp_arith::single_sub, &fp_arith::double_sub};
  static const FpFold kMul[2] = {&fp_arith::single_mul, &fp_arith::double_mul};
  static const FpFold kDiv[2] = {&fp_arith::single_div, &fp_arith::double_div};
  switch (ir::kind(op)) {
    case ir::Kind_binary_operator::Add:
      return kAdd;
    case ir::Kind_binary_operator::Subtract:
      return kSub;
    case ir::Kind_binary_operator::Multiply:
      return kMul;
    case ir::Kind_binary_operator::Divide:
      return kDiv;
    default:
      return nullptr;
  }
}

Int const_raw_value(const ir::Type_const& c) {
  using C = ir::Kind_const;
  switch (ir::kind(c)) {
    case C::ConstInt:
      return std::get<ir::ConstInt>(c).value;
    case C::ConstLong:
      return std::get<ir::ConstLong>(c).value;
    case C::ConstLongLong:
      return std::get<ir::ConstLongLong>(c).value;
    case C::ConstUInt:
      return std::get<ir::ConstUInt>(c).value;
    case C::ConstULong:
      return std::get<ir::ConstULong>(c).value;
    case C::ConstULongLong:
      return std::get<ir::ConstULongLong>(c).value;
    case C::ConstChar:
      return std::get<ir::ConstChar>(c).value;
    case C::ConstUChar:
      return std::get<ir::ConstUChar>(c).value;
    case C::ConstBool:
      return std::get<ir::ConstBool>(c).value;
    case C::ConstBitInt:
      return std::get<ir::ConstBitInt>(c).value;
    default:
      throw InternalError("not an integer constant: " + asdl::py_repr(c));
  }
}

Int parse_decimal(std::string_view digits) {
  Int v = 0;
  bool negative = false;
  std::size_t i = 0;
  if (!digits.empty() && (digits[0] == '-' || digits[0] == '+')) {
    negative = digits[0] == '-';
    i = 1;
  }
  if (i >= digits.size()) {
    throw InternalError("parse_decimal: not a decimal integer: " + pyrepr::string(digits));
  }
  for (; i < digits.size(); ++i) {
    const char c = digits[i];
    if (c < '0' || c > '9') {
      throw InternalError("parse_decimal: not a decimal integer: " + pyrepr::string(digits));
    }
    v = v * Int(10) + Int(c - '0');
  }
  return negative ? -v : v;
}

}  // namespace

Int coerce_init_const_value(const ir::Type_const& c, const Type& target_type) {
  const Type src_type = constant_type(c);
  Int raw = 0;
  if (asdl::isa<ir::ConstNullptr>(c)) {
    // `nullptr` has a null `void *`'s representation (C23 §7.21.2p3),
    // all zero bytes, and converts to `false` and to null pointers
    // (§6.3.2.4p1).
    raw = 0;
  } else if (const auto* f = std::get_if<ir::ConstFloat>(&c)) {
    raw = f->bits;
  } else if (const auto* d = std::get_if<ir::ConstDouble>(&c)) {
    raw = d->bits;
  } else {
    raw = coerce_int_to_type(const_raw_value(c), src_type);
  }
  return coerce_init_value(raw, src_type, target_type);
}

Int coerce_init_value(Int value, const Type& source_type, const Type& target_type) {
  const Type& source = strip_quals(source_type);
  const Type& target = strip_quals(target_type);
  if (types_equal(source, target)) {
    return value;
  }
  if (asdl::isa<ir::Bool>(target)) {
    // C99 §6.3.1.2: 0 if the value compares equal to 0, else 1.
    if (asdl::isa<ir::Float>(source)) {
      return (value & Int(0x7FFFFFFF)) != Int(0) ? 1 : 0;
    }
    if (asdl::isa<ir::Double>(source)) {
      return (value & Int(0x7FFFFFFFFFFFFFFFLL)) != Int(0) ? 1 : 0;
    }
    if (is_integer_type(source)) {
      value = coerce_int_to_type(value, source);
    }
    return value != Int(0) ? 1 : 0;
  }
  const bool src_is_fp = asdl::isa<ir::Float, ir::Double>(source);
  const bool tgt_is_fp = asdl::isa<ir::Float, ir::Double>(target);
  if (src_is_fp && tgt_is_fp) {
    if (asdl::isa<ir::Float>(source)) {
      return fp_arith::single_bits_to_double_bits(value);
    }
    return fp_arith::double_bits_to_single_bits(value);
  }
  if (!src_is_fp && tgt_is_fp) {
    if (asdl::isa<ir::Float>(target)) {
      return fp_arith::int_to_single_bits(value);
    }
    return fp_arith::int_to_double_bits(value);
  }
  if (src_is_fp && !tgt_is_fp) {
    // IEEE 754 bits become an integer, truncated toward zero (C99
    // §6.3.1.4).
    value = floating_bits_to_int(value, asdl::isa<ir::Float>(source), target);
  }
  if (is_integer_type(target)) {
    return coerce_int_to_type(value, target);
  }
  return value;
}

Type constant_type(const ir::Type_const& c) {
  using C = ir::Kind_const;
  switch (ir::kind(c)) {
    case C::ConstInt:
      return ir::Int{};
    case C::ConstUInt:
      return ir::UInt{};
    case C::ConstLong:
      return ir::Long{};
    case C::ConstULong:
      return ir::ULong{};
    case C::ConstLongLong:
      return ir::LongLong{};
    case C::ConstULongLong:
      return ir::ULongLong{};
    case C::ConstFloat:
      return ir::Float{};
    case C::ConstDouble:
      return ir::Double{};
    case C::ConstChar:
      return ir::SChar{};
    case C::ConstUChar:
      return ir::UChar{};
    case C::ConstBool:
      return ir::Bool{};
    case C::ConstNullptr:
      return ir::NullptrT{};
    case C::ConstBitInt: {
      const auto& b = std::get<ir::ConstBitInt>(c);
      return ir::BitInt{.width = b.width, .is_signed = b.is_signed};
    }
  }
  throw InternalError("constant_type: a constant of no kind the type checker knows");
}

AddressInit address_constant(const Exp& exp, const std::string& name, const SymbolTable* symbols,
                             const TypeTable* types) {
  return AddressConstant(name, symbols, types).pointer(exp);
}

std::optional<Int> null_based_offset(const Exp& exp, const TypeTable* types) {
  return NullBasedOffset(types).pointer(exp);
}

ValueTree const_init_value(const Exp& exp, const Type& target_type, const std::string& name,
                           const SymbolTable* symbols, const TypeTable* types) {
  switch (ir::kind(exp)) {
    case E::Constant:
      return tree_int(coerce_init_const_value(std::get<ir::Constant>(exp).const_, target_type));
    case E::Var:
    case E::Dot:
    case E::CompoundLiteral: {
      const auto named = ce::named_constant(exp);
      if (named && !asdl::isa<ir::Array, ir::Structure, ir::Union>(strip_quals(named->type))) {
        // A named constant (C23 §6.6p7): a `constexpr` object, or a
        // member of one, with the value the object has.
        return coerce_tree(named->value, strip_quals(named->type), target_type);
      }
      break;
    }
    case E::Cast: {
      const auto& c = std::get<ir::Cast>(exp);
      const ValueTree inner = const_init_value(*c.exp, c.target_type, name, symbols, types);
      return coerce_tree(inner, c.target_type, target_type);
    }
    default:
      break;
  }
  const std::optional<Type>& t = data_type_of(exp);
  if (asdl::isa<ir::AddressOf, ir::Binary>(exp) && t && is_pointer_type(*t)) {
    return converted_address(tree_address(address_constant(exp, name, symbols, types)),
                             target_type);
  }
  if (const auto* u = std::get_if<ir::Unary>(&exp)) {
    if (asdl::isa<ir::Plus>(u->op) && is_fp(t)) {
      return const_init_value(*u->exp, target_type, name, symbols, types);
    }
    if (asdl::isa<ir::Negate>(u->op) && is_fp(t)) {
      const Type fp_t = strip_quals(*t);
      const bool single = asdl::isa<ir::Float>(fp_t);
      const ValueTree bits = const_init_value(*u->exp, fp_t, name, symbols, types);
      if (bits.kind != ValueTree::Kind::kInt) {
        throw InternalError("a negated floating initializer whose value tree isn't an integer");
      }
      const Int flipped = bits.integer ^ (Int(1) << (single ? 31 : 63));
      return tree_int(coerce_init_value(flipped, fp_t, target_type));
    }
  }
  if (const auto* b = std::get_if<ir::Binary>(&exp)) {
    if (is_fp(t)) {
      if (const FpFold* folds = fp_folds(b->op)) {
        const Type fp_t = strip_quals(*t);
        const ValueTree a = const_init_value(*b->left, fp_t, name, symbols, types);
        const ValueTree c = const_init_value(*b->right, fp_t, name, symbols, types);
        if (a.kind != ValueTree::Kind::kInt || c.kind != ValueTree::Kind::kInt) {
          throw InternalError("a floating fold of a value tree that isn't an integer");
        }
        const FpFold fold = folds[asdl::isa<ir::Float>(fp_t) ? 0 : 1];
        return tree_int(coerce_init_value(fold(a.integer, c.integer), fp_t, target_type));
      }
    }
  }
  if (asdl::isa<ir::Unary, ir::Binary, ir::Conditional, ir::SizeOfExp, ir::SizeOfType,
                ir::FunctionCall>(exp) &&
      t && is_integer_type(strip_quals(*t))) {
    const auto* call = std::get_if<ir::FunctionCall>(&exp);
    if (call == nullptr || builtin_functions::is_builtin(call->name)) {
      try {
        const auto [value, value_type] = ce::evaluate_integer_constant_expression(exp);
        return tree_int(coerce_init_value(value, value_type, target_type));
      } catch (const ce::ConstantExpressionError& e) {
        fail("initializer for static-storage object " + pyrepr::string(name) +
             " is not a constant expression: " + e.what());
      }
    }
  }
  fail("initializer for static-storage object " + pyrepr::string(name) +
       " is not a constant expression");
}

ValueTree zero_aggregate(const Type& type, const TypeTable* types) {
  const Type& t = strip_quals(type);
  if (const auto* a = std::get_if<ir::Array>(&t)) {
    std::vector<ValueTree> items;
    for (Int i = 0; i < a->size; i += Int(1)) {
      items.push_back(zero_aggregate(*a->element_type, types));
    }
    return tree_tuple(std::move(items));
  }
  if (asdl::isa<ir::Structure, ir::Union>(t)) {
    if (types == nullptr) {
      return tree_tuple({});
    }
    const StructLayout* layout = types->find(tag_of(t));
    if (layout == nullptr || !layout->complete) {
      return tree_tuple({});
    }
    std::vector<ValueTree> items;
    if (asdl::isa<ir::Union>(t)) {
      if (layout->members.empty()) {
        return tree_tuple({});
      }
      items.push_back(zero_aggregate(layout->members[0].type, types));
      return tree_tuple(std::move(items));
    }
    for (const MemberInfo& m : layout->members) {
      items.push_back(zero_aggregate(m.type, types));
    }
    return tree_tuple(std::move(items));
  }
  return tree_int(0);
}

bool is_char_element(const Type& t) {
  return asdl::isa<ir::Char, ir::SChar, ir::UChar>(strip_quals(t));
}

std::vector<std::optional<Int>> param_zeropage(const std::vector<std::string>& markers) {
  bool any = false;
  for (const std::string& m : markers) {
    any = any || (!m.empty() && m[0] == '@');
  }
  if (!any) {
    return {};
  }
  std::vector<std::optional<Int>> out;
  for (const std::string& m : markers) {
    if (!m.empty() && m[0] == '@') {
      out.push_back(parse_decimal(std::string_view(m).substr(1)));
    } else {
      out.push_back(std::nullopt);
    }
  }
  return out;
}

Type size_from_initializer(const Type& t, const Exp* init, std::string_view what) {
  const auto* a = std::get_if<ir::Array>(&t);
  if (a == nullptr || a->size != Int(0) || init == nullptr) {
    return t;
  }
  Int size = 0;
  if (const auto* s = std::get_if<ir::String>(init); s != nullptr &&
                                                      is_char_element(*a->element_type)) {
    size = as_int(code_point_count(s->str)) + Int(1);
  } else if (const auto* list = std::get_if<ir::InitList>(init)) {
    if (list->items.empty()) {
      fail(std::string(what) +
           " has unknown size, so it can't be initialized by the empty initializer `{}`, which "
           "has no elements to give it a size (C23 §6.7.11p4)");
    }
    // When the parser sizes an array of scalars, the list still has its
    // designators, because `positional_initializer` leaves such a list
    // unchanged. So an item goes at the index its designator gives, or
    // after the item before it, and the largest index gives the size (C23
    // §6.7.11p25).
    Int next = 0;
    for (const Exp& item : list->items) {
      if (const auto* d = std::get_if<ir::Designation>(&item)) {
        if (const auto* at = std::get_if<ir::IndexDesignator>(&d->designators.front())) {
          next = at->index;
        }
      }
      next += Int(1);
      size = std::max(size, next);
    }
  } else {
    return t;
  }
  return ir::Array{.element_type = *a->element_type, .size = size};
}

Exp empty_init_zero(const Type& type) {
  const Type& t = strip_quals(type);
  if (asdl::isa<ir::Float>(t)) {
    return ir::Constant{.const_ = ir::ConstFloat{.bits = 0}, .data_type = std::nullopt};
  }
  if (asdl::isa<ir::Double>(t)) {
    return ir::Constant{.const_ = ir::ConstDouble{.bits = 0}, .data_type = std::nullopt};
  }
  return ir::Constant{.const_ = ir::ConstInt{.value = 0}, .data_type = std::nullopt};
}

Exp unbrace_scalar_init(Exp init, const Type& t, std::string_view what) {
  auto* list = std::get_if<ir::InitList>(&init);
  if (list == nullptr) {
    return init;
  }
  if (list->items.empty()) {
    return empty_init_zero(t);
  }
  if (list->items.size() > 1) {
    fail("too many initializers for " + std::string(what) + ": " +
         std::to_string(list->items.size()) +
         " given, and a scalar's braces hold one expression (C23 §6.7.11p12)");
  }
  if (asdl::isa<ir::InitList>(list->items[0])) {
    fail("unexpected nested initializer for " + std::string(what) +
         ": a scalar's initializer is one expression, optionally in one pair of braces, or the "
         "empty initializer `{}` (C23 §6.7.11p12)");
  }
  Exp item = std::move(list->items[0]);
  return item;
}

std::optional<Type> composite_array(const Type& a, const Type& b) {
  const auto* aa = std::get_if<ir::Array>(&a);
  const auto* ba = std::get_if<ir::Array>(&b);
  if (aa == nullptr || ba == nullptr) {
    return std::nullopt;
  }
  if (!types_equal(*aa->element_type, *ba->element_type)) {
    return std::nullopt;
  }
  if (aa->size == Int(0)) {
    return b;
  }
  if (ba->size == Int(0)) {
    return a;
  }
  return std::nullopt;
}

ValueTree string_to_value_tuple(const std::string& s, Int n) {
  std::vector<ValueTree> out;
  for (const std::uint32_t c : pyrepr::code_points(s)) {
    out.push_back(tree_int(Int(static_cast<long long>(c & 0xFF))));
  }
  while (as_int(out.size()) < n) {
    out.push_back(tree_int(0));
  }
  return tree_tuple(std::move(out));
}

namespace {

// Replaces the subobject that `designators` name in `tree`, the value of
// an object of type `t0`, by `value`.
void replace_subobject(ValueTree& tree, const Type& t0,
                       const std::vector<ir::Type_designator>& designators,
                       const TypeTable& types, ValueTree value) {
  ValueTree* at = &tree;
  Type t = strip_quals(t0);
  for (std::size_t i = 0; i < designators.size(); ++i) {
    const ir::Type_designator& d = designators[i];
    std::size_t k = 0;
    if (const auto* index = std::get_if<ir::IndexDesignator>(&d)) {
      k = static_cast<std::size_t>(index->index);
    } else {
      const std::string& member = std::get<ir::MemberDesignator>(d).member;
      const std::vector<MemberInfo>& members = types.find(tag_of(t))->members;
      while (members.at(k).name != member) {
        ++k;
      }
      if (asdl::isa<ir::Union>(t)) {
        const auto held = at->kind == ValueTree::Kind::kUnion ? static_cast<std::size_t>(at->member)
                                                               : std::size_t{0};
        if (i + 1 == designators.size()) {
          *at = k == 0 ? tree_tuple({std::move(value)}) : tree_union(as_int(k), std::move(value));
          return;
        }
        if (k != held) {
          fail("the initializer of a static object sets part of member " +
               pyrepr::string(member_name(member)) +
               " of a union, and the constant that initializes the whole union before that sets "
               "another member. c6502 doesn't work out the rest of the member from the bytes of "
               "the other one, so initialize the whole member instead");
        }
        k = 0;
      }
    }
    at = &at->items.at(k);
    t = strip_quals(designators::designated_type(t, {d}, types));
  }
  *at = std::move(value);
}

}  // namespace

ValueTree const_init_aggregate(const Exp& init, const Type& var_type0, const std::string& name,
                               const SymbolTable* symbols, const TypeTable* types) {
  const Type& var_type = strip_quals(var_type0);
  if (const auto* a = std::get_if<ir::Array>(&var_type)) {
    if (const auto* s = std::get_if<ir::String>(&init);
        s != nullptr && is_char_element(*a->element_type)) {
      return string_to_value_tuple(s->str, a->size);
    }
    const auto* list = std::get_if<ir::InitList>(&init);
    if (list == nullptr) {
      fail("static array " + pyrepr::string(name) +
           " requires a brace-enclosed initializer (`{...}`)");
    }
    std::vector<ValueTree> items;
    for (Int i = 0; i < a->size; i += Int(1)) {
      const auto index = static_cast<std::size_t>(i);
      if (index < list->items.size()) {
        items.push_back(
            const_init_aggregate(list->items[index], *a->element_type, name, symbols, types));
      } else {
        items.push_back(zero_aggregate(*a->element_type, types));
      }
    }
    return tree_tuple(std::move(items));
  }
  if (asdl::isa<ir::Structure, ir::Union>(var_type)) {
    if (const auto* update = std::get_if<ir::StructUpdate>(&init)) {
      if (types == nullptr) {
        throw InternalError("const_init_aggregate: a StructUpdate without the struct's layout");
      }
      ValueTree value = const_init_aggregate(*update->base, var_type, name, symbols, types);
      for (const Exp& item : update->updates) {
        const auto& u = std::get<ir::Designation>(item);
        const Type t = designators::designated_type(var_type, u.designators, *types);
        replace_subobject(value, var_type, u.designators, *types,
                          const_init_aggregate(*u.init, t, name, symbols, types));
      }
      return value;
    }
    const auto* list = std::get_if<ir::InitList>(&init);
    if (list == nullptr) {
      // A structure or union constant (C23 §6.6p13), such as a
      // `constexpr struct s` object, has the value tree of its object.
      const auto named = ce::named_constant(init);
      if (named && types_equal(strip_quals(named->type), var_type)) {
        return named->value;
      }
      fail("the initializer of static struct/union " + pyrepr::string(name) +
           " must be a constant expression, and an expression of struct or union type is one "
           "only when it names a `constexpr` object or compound literal, or a member of one "
           "(C23 §6.7.11p5)");
    }
    if (types == nullptr) {
      fail("static struct/union " + pyrepr::string(name) + " initializer requires a TypeTable");
    }
    const StructLayout* found = types->find(tag_of(var_type));
    if (found == nullptr || !found->complete) {
      fail("static struct/union " + pyrepr::string(name) + " has incomplete type");
    }
    const StructLayout layout = *found;
    std::vector<MemberInfo> members;
    if (asdl::isa<ir::Union>(var_type)) {
      // Per C99 §6.7.8p16, a list without designators initializes only
      // the first member of a union, and a designator may choose another
      // member.
      const int k = union_member_index(layout, *list);
      if (k != 0) {
        const Type& m_type = layout.members[static_cast<std::size_t>(k)].type;
        ValueTree value = !list->items.empty()
                              ? const_init_aggregate(list->items[0], m_type, name, symbols, types)
                              : zero_aggregate(m_type, types);
        return tree_union(k, std::move(value));
      }
      if (!layout.members.empty()) {
        members.push_back(layout.members[0]);
      }
    } else {
      members = layout.members;
    }
    std::vector<ValueTree> items;
    for (std::size_t i = 0; i < members.size(); ++i) {
      if (i < list->items.size()) {
        items.push_back(const_init_aggregate(list->items[i], members[i].type, name, symbols, types));
      } else {
        items.push_back(zero_aggregate(members[i].type, types));
      }
    }
    return tree_tuple(std::move(items));
  }
  return const_init_value(init, var_type0, name, symbols, types);
}

int union_member_index(const StructLayout& layout, const ir::InitList& init) {
  if (!init.union_member) {
    return 0;
  }
  for (std::size_t k = 0; k < layout.members.size(); ++k) {
    if (layout.members[k].name == *init.union_member) {
      return static_cast<int>(k);
    }
  }
  fail("union '" + layout.tag + "' has no member named " + pyrepr::string(*init.union_member));
}

void TypeChecker::check_block(ir::Type_block& block) {
  for (ir::Type_block_item& item : std::get<ir::Block>(block).block_item) {
    check_block_item(item);
  }
}

void TypeChecker::check_block_item(ir::Type_block_item& item) {
  if (auto* s = std::get_if<ir::S>(&item)) {
    check_statement(*s->statement);
    return;
  }
  check_block_declaration(*std::get<ir::D>(item).declaration);
}

void TypeChecker::check_block_declaration(ir::Type_declaration& decl) {
  switch (ir::kind(decl)) {
    case ir::Kind_declaration::VarDecl:
      check_block_var(std::get<ir::VarDecl>(decl).var_decl);
      return;
    case ir::Kind_declaration::FunctionDecl:
      check_function_decl(*std::get<ir::FunctionDecl>(decl).function_decl);
      return;
    case ir::Kind_declaration::StructDecl:
      check_struct_decl(std::get<ir::StructDecl>(decl).struct_decl);
      return;
  }
}

Exp TypeChecker::normalize_init(Exp init, const Type& t, const std::optional<std::string>& name) {
  std::optional<std::string> what;
  if (name) {
    what = display_name(*name);
  }
  const designators::Lookup lookup{
      .types = types, .type_of = [&](const std::string& n) -> std::optional<Type> {
        const Symbol* symbol = symbols.find(n);
        if (symbol != nullptr) {
          return symbol->type;
        }
        // The object is in scope in its own initializer.
        return n == name ? std::optional<Type>(t) : std::nullopt;
      }};
  return designators::normalize_initializer(std::move(init), t, lookup, what);
}

void TypeChecker::check_block_var(ir::Type_var_decl& vd) {
  if (vd.init) {
    vd.init = normalize_init(std::move(*vd.init), vd.data_type, vd.name);
  }
  if (vd.is_constexpr) {
    begin_constexpr(vd);
  }
  check_block_var_body(vd);
  if (vd.is_constexpr) {
    end_constexpr(vd);
  }
}

void TypeChecker::declare_automatic(const ir::Type_var_decl& vd, const Type& t) {
  const bool is_register = vd.storage_class && asdl::isa<ir::Register>(*vd.storage_class);
  if (is_register) {
    check_register_object(vd.data_type, 1, "register local " + pyrepr::string(vd.name));
  }
  symbols.insert_or_assign(
      vd.name, Symbol{.type = t, .attrs = LocalAttr{.register_ = is_register, .was_bool = false}});
  check_object_alignment(vd);
}

void TypeChecker::check_block_var_body(ir::Type_var_decl& vd) {
  // The object is in scope in its own initializer with the type it's
  // declared with, which for `int a[] = {sizeof a};` is incomplete until
  // the initializer ends (C99 §6.7.8p22), so `sizeof a` is an error.
  const Type declared = vd.data_type;
  vd.data_type = size_from_initializer(vd.data_type, vd.init ? &*vd.init : nullptr,
                                       "array " + pyrepr::string(display_name(vd.name)));
  if (!is_declarable_object_type(vd.data_type)) {
    fail("object " + pyrepr::string(vd.name) + " declared with non-object type " +
         asdl::py_repr(vd.data_type));
  }
  const bool is_extern_decl = vd.storage_class && asdl::isa<ir::Extern>(*vd.storage_class);
  const bool is_static = vd.storage_class && asdl::isa<ir::Static>(*vd.storage_class);
  const bool require_complete =
      asdl::isa<ir::Structure, ir::Union, ir::Array>(strip_quals(vd.data_type)) && !is_extern_decl;
  check_well_formed(vd.data_type, "object " + pyrepr::string(vd.name), require_complete);
  if (is_extern_decl) {
    if (vd.init) {
      fail("block-scope `extern` declaration of " + pyrepr::string(vd.name) +
           " may not have an initializer");
    }
    const Symbol* prior = symbols.find(vd.name);
    bool is_global = true;
    if (prior != nullptr && std::holds_alternative<StaticAttr>(prior->attrs)) {
      is_global = std::get<StaticAttr>(prior->attrs).is_global;
    } else if (prior != nullptr && std::holds_alternative<FunAttr>(prior->attrs)) {
      fail(pyrepr::string(vd.name) +
           " previously declared as a function, now redeclared as an object");
    }
    add_or_merge_static_object(vd.name, vd.data_type, NoInitializer{}, is_global, vd.placement,
                               vd.section);
    check_object_alignment(vd);
    return;
  }
  if (vd.placement && asdl::isa<ir::Absolute>(*vd.placement)) {
    fail("`[[c6502::address(...)]]` needs an `extern` declaration, since " +
         pyrepr::string(display_name(vd.name)) + " names memory the program doesn't own");
  }
  if (vd.placement && !is_static) {
    fail("`[[c6502::zeropage]]` needs an object with static storage; " +
         pyrepr::string(display_name(vd.name)) +
         " is automatic (declare it `static` or at file scope)");
  }
  if (vd.section && !is_static) {
    fail("`[[c6502::section(...)]]` needs an object with static storage; " +
         pyrepr::string(display_name(vd.name)) +
         " is automatic (declare it `static` or at file scope)");
  }
  if (is_static) {
    if (init_names_itself(vd)) {
      // The object is in scope in its own initializer, as in `static
      // void *p = &p;`, so it's declared before the initializer is
      // checked. The declaration after the check replaces this one.
      symbols.insert_or_assign(
          vd.name, Symbol{.type = declared, .attrs = StaticAttr{.initial_value = Tentative{}}});
    }
    InitialValue initial;
    if (!vd.init) {
      // `static int x;` and `static int a[N];` are zero-initialized (C99
      // §6.7.8p10), an array as a tuple of zeros of its size.
      initial = Initial{zero_aggregate(vd.data_type, &types)};
    } else if (auto* arr = std::get_if<ir::Array>(&vd.data_type)) {
      const ir::Array arr_type = *arr;
      if (auto* s = std::get_if<ir::String>(&*vd.init);
          s != nullptr && is_char_element(*arr_type.element_type)) {
        check_string_array_init(*s, arr_type, vd.name);
        initial = Initial{string_to_value_tuple(s->str, arr_type.size)};
      } else {
        auto* list = std::get_if<ir::InitList>(&*vd.init);
        if (list == nullptr) {
          fail("static array " + pyrepr::string(vd.name) +
               " requires a brace-enclosed initializer (`{...}`)");
        }
        check_array_init_list(*list, arr_type, vd.name);
        initial = Initial{const_init_aggregate(*vd.init, vd.data_type, vd.name, &symbols, &types)};
      }
    } else if (asdl::isa<ir::Structure, ir::Union>(strip_quals(vd.data_type))) {
      if (auto* list = std::get_if<ir::InitList>(&*vd.init)) {
        const Type struct_type = vd.data_type;
        check_struct_init_list(*list, struct_type, vd.name);
        initial = Initial{const_init_aggregate(*vd.init, vd.data_type, vd.name, &symbols, &types)};
      } else {
        auto value = structure_constant_init(vd);
        if (!value) {
          fail("static struct/union " + pyrepr::string(vd.name) +
               " requires a brace-enclosed initializer (`{...}`)");
        }
        initial = Initial{std::move(*value)};
      }
    } else {
      Exp init = unbrace_scalar_init(std::move(*vd.init), vd.data_type,
                                     "scalar variable " + pyrepr::string(display_name(vd.name)));
      check_exp(init);
      init = decay_if_array(std::move(init));
      vd.init = convert_to(std::move(init), vd.data_type);
      initial =
          Initial{const_init_value(*vd.init, vd.data_type, vd.name, &symbols, &types)};
    }
    check_section(vd.name, vd.section, std::nullopt, vd.placement);
    StaticAttr attr;
    attr.initial_value = std::move(initial);
    attr.is_global = false;
    attr.zeropage = vd.placement.has_value();
    if (vd.placement) {
      if (const auto* zp = std::get_if<ir::ZeroPage>(&*vd.placement)) {
        attr.zp_address = zp->address;
      } else {
        attr.zp_address = std::get<ir::Absolute>(*vd.placement).address;
      }
    }
    attr.section = vd.section;
    symbols.insert_or_assign(vd.name, Symbol{.type = vd.data_type, .attrs = std::move(attr)});
    check_object_alignment(vd);
    return;
  }
  declare_automatic(vd, declared);
  if (!vd.init) {
    return;
  }
  // C99 §6.7.3p8 puts the qualifiers of an array on its elements, and a
  // struct's ride at the object, so a top-level qualifier is stripped
  // for the dispatch on the aggregate's shape.
  const Type data_type_uq = strip_quals(vd.data_type);
  if (const auto* arr = std::get_if<ir::Array>(&data_type_uq)) {
    if (auto* s = std::get_if<ir::String>(&*vd.init);
        s != nullptr && is_char_element(*arr->element_type)) {
      check_string_array_init(*s, *arr, vd.name);
    } else {
      auto* list = std::get_if<ir::InitList>(&*vd.init);
      if (list == nullptr) {
        fail("array " + pyrepr::string(vd.name) +
             " requires a brace-enclosed initializer (`{...}`)");
      }
      check_array_init_list(*list, *arr, vd.name);
    }
  }
  // An array of unknown size has its initializer's size from here on.
  symbols.find(vd.name)->type = vd.data_type;
  if (asdl::isa<ir::Array>(data_type_uq)) {
    return;
  }
  if (asdl::isa<ir::Structure, ir::Union>(data_type_uq)) {
    if (auto* list = std::get_if<ir::InitList>(&*vd.init)) {
      check_struct_init_list(*list, data_type_uq, vd.name);
      return;
    }
    check_exp(*vd.init);
    const std::optional<Type> init_t = data_type_of(*vd.init);
    if (!init_t || !types_equal(strip_quals(*init_t), data_type_uq)) {
      fail("struct/union " + pyrepr::string(vd.name) + ": initializer has type " +
           repr_or_none(init_t) + ", expected " + asdl::py_repr(vd.data_type));
    }
    return;
  }
  Exp init = unbrace_scalar_init(std::move(*vd.init), vd.data_type,
                                 "scalar variable " + pyrepr::string(display_name(vd.name)));
  check_exp(init);
  init = decay_if_array(std::move(init));
  vd.init = convert_to(std::move(init), vd.data_type);
}

std::optional<NamedConstant> TypeChecker::named_constant(const Exp& exp) {
  if (const auto* v = std::get_if<ir::Var>(&exp)) {
    const auto it = constexpr_values.find(v->name);
    return it == constexpr_values.end() ? std::nullopt : std::optional<NamedConstant>(it->second);
  }
  if (const auto* c = std::get_if<ir::CompoundLiteral>(&exp)) {
    // A `constexpr` compound literal is a compound literal constant
    // (C23 §6.6p6), recorded by its name as an object is.
    const auto it = constexpr_values.find(c->name);
    return it == constexpr_values.end() ? std::nullopt : std::optional<NamedConstant>(it->second);
  }
  const auto* dot = std::get_if<ir::Dot>(&exp);
  if (dot == nullptr) {
    return std::nullopt;
  }
  const auto base = named_constant(*dot->operand);
  if (!base) {
    return std::nullopt;
  }
  const Type& st = strip_quals(base->type);
  if (!asdl::isa<ir::Structure, ir::Union>(st)) {
    return std::nullopt;
  }
  const StructLayout* layout = types.find(tag_of(st));
  if (layout == nullptr) {
    return std::nullopt;
  }
  const ValueTree& value = base->value;
  if (value.kind == ValueTree::Kind::kUnion) {
    const MemberInfo& member = layout->members.at(static_cast<std::size_t>(value.member));
    if (member.name != dot->member) {
      throw ce::ConstantExpressionError(
          "member " + pyrepr::string(member_name(dot->member)) +
          " of a union constant isn't the member its initializer sets, and only that one is a "
          "constant (C23 §6.6p16)");
    }
    return NamedConstant{member.type, value.items.at(0)};
  }
  for (std::size_t i = 0; i < layout->members.size(); ++i) {
    const MemberInfo& m = layout->members[i];
    if (m.name != dot->member) {
      continue;
    }
    if (value.kind != ValueTree::Kind::kTuple) {
      throw InternalError("a member of a constant structure whose value tree isn't a tuple");
    }
    if (i >= value.items.size()) {
      throw ce::ConstantExpressionError(
          "member " + pyrepr::string(member_name(m.name)) +
          " of a union constant isn't the member its initializer sets, and only that one is a "
          "constant (C23 §6.6p16)");
    }
    return NamedConstant{m.type, value.items[i]};
  }
  return std::nullopt;
}

std::optional<ValueTree> TypeChecker::structure_constant_init(ir::Type_var_decl& vd) {
  check_exp(*vd.init);
  const auto named = ce::named_constant(*vd.init);
  if (!named || !types_equal(strip_quals(named->type), strip_quals(vd.data_type))) {
    return std::nullopt;
  }
  return named->value;
}

bool TypeChecker::init_names_itself(const ir::Type_var_decl& vd, bool evaluated_only) {
  if (!vd.init) {
    return false;
  }
  Exp init = *vd.init;
  bool named = false;
  parser::walk_exp(init, [&](Exp& e) {
    if (auto* s = std::get_if<ir::SizeOfExp>(&e); s != nullptr && evaluated_only) {
      // The operand of `sizeof` isn't evaluated, so the walk skips it.
      *s->exp = ir::Constant{.const_ = ir::ConstInt{.value = 0}};
    } else if (const auto* v = std::get_if<ir::Var>(&e)) {
      named = named || v->name == vd.name;
    }
  });
  return named;
}

void TypeChecker::begin_constexpr(ir::Type_var_decl& vd) {
  const std::string name = display_name(vd.name);
  if (init_names_itself(vd, true)) {
    fail("the initializer of `constexpr` object " + pyrepr::string(name) + " names " +
         pyrepr::string(name) +
         ", whose value isn't known until the initializer ends, and c6502 takes no use of it "
         "there (C23 §6.7.2p6 requires a constant expression)");
  }
  if (const auto volatile_desc = volatile_part(vd.data_type)) {
    fail("`constexpr` object " + pyrepr::string(name) + " has " + *volatile_desc +
         ", and a constexpr object can't have a volatile type, or a member of one (C23 "
         "§6.7.2p5)");
  }
  if (!vd.init) {
    throw InternalError("a constexpr object without an initializer");
  }
  // An initializer that names the object only in `sizeof`, as in
  // `constexpr int x = sizeof x;`, is checked with the object's type,
  // and the declaration that `check_block_var_body` or
  // `check_file_scope_var_body` makes comes after the check. No symbol
  // of that name exists yet, since a constexpr object is the one
  // declaration of its name, so one stands in for the check.
  const bool named = init_names_itself(vd) && symbols.find(vd.name) == nullptr;
  if (named) {
    symbols.insert_or_assign(vd.name, Symbol{.type = vd.data_type, .attrs = LocalAttr{}});
  }
  check_constexpr_init(*vd.init, vd.data_type, name);
  if (named) {
    symbols.erase(vd.name);
  }
}

void TypeChecker::end_constexpr(ir::Type_var_decl& vd) {
  const std::string name = display_name(vd.name);
  const Symbol* sym = symbols.find(vd.name);
  ValueTree value;
  const StaticAttr* attr = sym != nullptr ? std::get_if<StaticAttr>(&sym->attrs) : nullptr;
  if (attr != nullptr && std::holds_alternative<Initial>(attr->initial_value)) {
    value = std::get<Initial>(attr->initial_value).value;
  } else {
    if (!vd.init) {
      throw InternalError("a constexpr object without an initializer");
    }
    try {
      value = const_init_aggregate(*vd.init, vd.data_type, vd.name, &symbols, &types);
    } catch (const TypeCheckError& e) {
      fail("the initializer of `constexpr` object " + pyrepr::string(name) +
           " must be a constant expression (C23 §6.7.2p6): " +
           replace_all(e.what(), pyrepr::string(vd.name), pyrepr::string(name)));
    }
  }
  if (has_address(value)) {
    fail("`constexpr` object " + pyrepr::string(name) +
         " holds a pointer that isn't null, and a constexpr pointer must be null (C23 §6.7.2p6)");
  }
  constexpr_values.insert_or_assign(vd.name, NamedConstant{vd.data_type, std::move(value)});
}

bool TypeChecker::has_address(const ValueTree& value) {
  switch (value.kind) {
    case ValueTree::Kind::kAddress:
      return true;
    case ValueTree::Kind::kUnion:
    case ValueTree::Kind::kTuple:
      for (const ValueTree& v : value.items) {
        if (has_address(v)) {
          return true;
        }
      }
      return false;
    default:
      return false;
  }
}

std::optional<std::string> TypeChecker::volatile_part(const Type& t, std::set<std::string>* seen) {
  std::set<std::string> own;
  if (seen == nullptr) {
    seen = &own;
  }
  switch (ir::kind(t)) {
    case K::Volatile:
      return "the volatile type " + c_type(t);
    case K::Const:
      return volatile_part(*std::get<ir::Const>(t).referenced_type, seen);
    case K::Array:
      return volatile_part(*std::get<ir::Array>(t).element_type, seen);
    case K::Structure:
    case K::Union: {
      const std::string& tag = tag_of(t);
      if (seen->count(tag) != 0) {
        return std::nullopt;
      }
      seen->insert(tag);
      const StructLayout* found = types.find(tag);
      if (found == nullptr) {
        return std::nullopt;
      }
      const std::vector<MemberInfo> members = found->members;
      for (const MemberInfo& m : members) {
        if (const auto part = volatile_part(m.type, seen)) {
          return is_anonymous_member(m.name) ? part
                                             : "a volatile member " + pyrepr::string(m.name);
        }
      }
      return std::nullopt;
    }
    default:
      return std::nullopt;
  }
}

void TypeChecker::check_constexpr_init(const Exp& init, const Type& t, const std::string& name) {
  const Type st = strip_quals(t);
  if (const auto* arr = std::get_if<ir::Array>(&st)) {
    const auto* list = std::get_if<ir::InitList>(&init);
    const Exp* only = list == nullptr ? &init : (list->items.size() == 1 ? &list->items[0] : nullptr);
    if (only != nullptr) {
      if (const auto* s = std::get_if<ir::String>(only); s != nullptr &&
                                                          is_char_element(*arr->element_type)) {
        check_constexpr_string(*s, *arr->element_type, name);
        return;
      }
    }
    if (list != nullptr) {
      for (const Exp& item : list->items) {
        check_constexpr_init(item, *arr->element_type, name);
      }
    }
    return;
  }
  if (asdl::isa<ir::Structure, ir::Union>(st)) {
    if (const auto* update = std::get_if<ir::StructUpdate>(&init)) {
      // The base needn't be checked, because it's a named constant whose
      // values were checked against its members' types when it was
      // recorded in `constexpr_values`.
      for (const Exp& item : update->updates) {
        const auto& u = std::get<ir::Designation>(item);
        check_constexpr_init(*u.init, designators::designated_type(st, u.designators, types), name);
      }
      return;
    }
    const StructLayout* found = types.find(tag_of(st));
    const auto* list = std::get_if<ir::InitList>(&init);
    if (list == nullptr || found == nullptr) {
      return;
    }
    const StructLayout layout = *found;
    std::vector<MemberInfo> members;
    if (asdl::isa<ir::Union>(st)) {
      const auto k = static_cast<std::size_t>(union_member_index(layout, *list));
      if (k < layout.members.size()) {
        members.push_back(layout.members[k]);
      }
    } else {
      members = layout.members;
    }
    for (std::size_t i = 0; i < list->items.size() && i < members.size(); ++i) {
      check_constexpr_init(list->items[i], members[i].type, name);
    }
    return;
  }
  if (const auto* list = std::get_if<ir::InitList>(&init)) {
    if (list->items.size() == 1) {
      check_constexpr_init(list->items[0], t, name);
    }
    return;
  }
  if (!(is_integer_type(st) || is_floating_type(st))) {
    return;
  }
  Exp leaf = init;
  check_exp(leaf);
  leaf = decay_if_array(std::move(leaf));
  std::optional<Type> source;
  if (const auto& dt = data_type_of(leaf)) {
    source = strip_quals(*dt);
  }
  const auto failure = [&](const std::string& why) {
    fail("the initializer of `constexpr` object " + pyrepr::string(name) + " " + why);
  };
  if (source && is_integer_type(*source)) {
    Int value = 0;
    try {
      value = ce::evaluate_integer_constant_expression(leaf).first;
    } catch (const ce::ConstantExpressionError& e) {
      failure(std::string("isn't an integer constant expression (C23 §6.7.2p6): ") + e.what());
    }
    bool exact = false;
    if (is_integer_type(st)) {
      exact = asdl::isa<ir::Bool>(st) ? (value == Int(0) || value == Int(1))
                                      : coerce_int_to_type(value, st) == value;
    } else {
      const Int bits = coerce_init_value(value, *source, st);
      exact = coerce_init_value(bits, st, *source) == value;
    }
    if (!exact) {
      failure("has the value " + asdl::int_to_string(value) + ", which " + c_type(st) +
              " can't hold exactly, and a constexpr initializer can't change a value (C23 "
              "§6.7.2p5)");
    }
    return;
  }
  if (!source || !is_floating_type(*source)) {
    failure("has type " + c_type_or_none(source) + ", and an object of type " + c_type(st) +
            " takes an arithmetic constant expression (C23 §6.7.2p6)");
  }
  if (is_integer_type(st)) {
    failure("has the floating type " + c_type(*source) +
            ", and an object of integer type takes an integer constant expression (C23 "
            "§6.7.2p6)");
  }
  const ValueTree bits = const_init_value(leaf, *source, name, &symbols, &types);
  if (bits.kind != ValueTree::Kind::kInt) {
    throw InternalError("a floating initializer whose value isn't an integer");
  }
  const Int converted = coerce_init_value(bits.integer, *source, st);
  if (coerce_init_value(converted, st, *source) != bits.integer) {
    failure("has a " + c_type(*source) + " value that " + c_type(st) +
            " can't hold exactly, and a constexpr initializer can't change a value (C23 "
            "§6.7.2p5)");
  }
}

void TypeChecker::check_constexpr_string(const ir::String& s, const Type& element,
                                         const std::string& name) {
  if (!is_signed(strip_quals(element))) {
    return;
  }
  for (const std::uint32_t ch : pyrepr::code_points(s.str)) {
    if (ch > 127) {
      fail("the string that initializes `constexpr` array " + pyrepr::string(name) +
           " has the character " + std::to_string(ch) + ", which " +
           c_type(strip_quals(element)) +
           " can't hold, and a constexpr initializer can't change a value (C23 §6.7.2p5)");
    }
  }
}

Type TypeChecker::check_compound_literal(ir::CompoundLiteral& exp) {
  *exp.init = normalize_init(std::move(*exp.init), exp.target_type, std::nullopt);
  const Type t = size_from_initializer(exp.target_type, &*exp.init, "the compound literal's array");
  exp.target_type = t;
  const bool at_file_scope = !return_type.has_value();
  std::optional<ir::Type_storage_class> storage = exp.storage_class;
  if (at_file_scope) {
    if (storage && asdl::isa<ir::Register>(*storage)) {
      fail("a compound literal at file scope can't be `register` (C23 §6.5.3.6p4)");
    }
    storage = ir::Static{};
  }
  ir::Type_var_decl vd;
  vd.name = exp.name;
  vd.init = *exp.init;
  vd.data_type = t;
  vd.storage_class = storage;
  vd.is_constexpr = exp.is_constexpr;
  vd.alignment = exp.alignment;
  try {
    check_block_var(vd);
  } catch (const TypeCheckError& e) {
    std::string message = replace_all(e.what(), pyrepr::string(exp.name), "'(compound literal)'");
    message = replace_all(std::move(message), pyrepr::string(display_name(exp.name)),
                          "'(compound literal)'");
    fail(message);
  }
  *exp.init = std::move(*vd.init);
  exp.data_type = t;
  return t;
}

void TypeChecker::check_string_array_init(ir::String& init, const ir::Array& arr_type,
                                          const std::string& name) {
  const Int slen = as_int(code_point_count(init.str));
  if (slen > arr_type.size) {
    fail("string literal initializer for array " + pyrepr::string(name) + " has " +
         asdl::int_to_string(slen) + " bytes but the declared array size is " +
         asdl::int_to_string(arr_type.size) +
         " (C99 §6.7.8.14 requires the literal length to be ≤ the array size, with the null "
         "terminator omitted when the array has no room for it)");
  }
}

void TypeChecker::check_struct_item(Exp& item, const Type& t, const std::string& what) {
  if (auto* list = std::get_if<ir::InitList>(&item)) {
    check_struct_init_list(*list, t, what);
    return;
  }
  if (auto* update = std::get_if<ir::StructUpdate>(&item)) {
    check_struct_item(*update->base, t, what);
    for (Exp& e : update->updates) {
      auto& u = std::get<ir::Designation>(e);
      std::string spelled;
      for (const ir::Type_designator& d : u.designators) {
        if (const auto* index = std::get_if<ir::IndexDesignator>(&d)) {
          spelled += "[" + asdl::int_to_string(index->index) + "]";
        } else {
          spelled += "." + member_name(std::get<ir::MemberDesignator>(d).member);
        }
      }
      check_init_item(*u.init, designators::designated_type(t, u.designators, types),
                      ItemNames{.object = what,
                                .subobject = what + spelled,
                                .kind = "member",
                                .which = pyrepr::string(spelled.substr(1))});
    }
    return;
  }
  check_exp(item);
  const std::optional<Type> item_t = data_type_of(item);
  if (!item_t || !types_equal(strip_quals(*item_t), strip_quals(t))) {
    fail("struct/union " + pyrepr::string(what) + ": initializer has type " +
         repr_or_none(item_t) + ", expected " + asdl::py_repr(t));
  }
}

void TypeChecker::check_init_item(Exp& item, const Type& t, const ItemNames& names) {
  if (const auto* arr = std::get_if<ir::Array>(&strip_quals(t))) {
    if (auto* s = std::get_if<ir::String>(&item); s != nullptr &&
                                                  is_char_element(*arr->element_type)) {
      check_string_array_init(*s, *arr, names.subobject);
      return;
    }
    auto* list = std::get_if<ir::InitList>(&item);
    if (list == nullptr) {
      fail("expected nested initializer (`{...}`) " +
           std::string(names.kind == "element" ? "at index " : "for member ") + names.which +
           " of " + pyrepr::string(names.object) + "; " + names.kind + " type is " +
           asdl::py_repr(t));
    }
    check_array_init_list(*list, *arr, names.object);
  } else if (asdl::isa<ir::Structure, ir::Union>(strip_quals(t))) {
    check_struct_item(item, t, names.subobject);
  } else {
    Exp scalar = unbrace_scalar_init(std::move(item), t,
                                     names.kind + " " + names.which + " of " +
                                         pyrepr::string(display_name(names.object)));
    check_exp(scalar);
    scalar = decay_if_array(std::move(scalar));
    item = convert_to(std::move(scalar), t);
  }
}

void TypeChecker::check_struct_init_list(ir::InitList& init, const Type& struct_type0,
                                         const std::string& var_name) {
  const Type struct_type = strip_quals(struct_type0);
  const StructLayout* found = types.find(tag_of(struct_type));
  if (found == nullptr || !found->complete) {
    fail("struct/union " + pyrepr::string(var_name) + ": incomplete type '" +
         struct_keyword(struct_type) + " " + tag_of(struct_type) + "'");
  }
  const StructLayout layout = *found;
  std::vector<MemberInfo> members;
  if (asdl::isa<ir::Union>(struct_type)) {
    // Per C99 §6.7.8p16, a list without designators initializes the
    // first member of a union, so one item at most is allowed.
    const auto k = static_cast<std::size_t>(union_member_index(layout, init));
    if (k < layout.members.size()) {
      members.push_back(layout.members[k]);
    }
    if (init.items.size() > 1) {
      fail("too many initializers for union " + pyrepr::string(var_name) + ": " +
           std::to_string(init.items.size()) +
           " given, only one (the first member) is permitted without designators");
    }
  } else {
    members = layout.members;
    if (init.items.size() > members.size()) {
      fail("too many initializers for struct " + pyrepr::string(var_name) + ": " +
           std::to_string(init.items.size()) + " given, struct has " +
           std::to_string(members.size()) + " member" + (members.size() != 1 ? "s" : ""));
    }
  }
  for (std::size_t i = 0; i < init.items.size(); ++i) {
    if (i >= members.size()) {
      throw InternalError("check_struct_init_list: more items than members");
    }
    const std::string shown = member_name(members[i].name);
    check_init_item(init.items[i], members[i].type,
                    ItemNames{.object = var_name,
                              .subobject = var_name + "." + shown,
                              .kind = "member",
                              .which = pyrepr::string(shown)});
  }
  init.data_type = struct_type;
}

void TypeChecker::check_array_init_list(ir::InitList& init, const ir::Array& arr_type0,
                                        const std::string& var_name) {
  const ir::Array arr_type = arr_type0;
  if (as_int(init.items.size()) > arr_type.size) {
    fail("too many initializers for array " + pyrepr::string(var_name) + ": " +
         std::to_string(init.items.size()) + " given, array has " +
         asdl::int_to_string(arr_type.size) + " element" +
         (arr_type.size != Int(1) ? "s" : ""));
  }
  for (std::size_t i = 0; i < init.items.size(); ++i) {
    const std::string index = std::to_string(i);
    check_init_item(init.items[i], *arr_type.element_type,
                    ItemNames{.object = var_name,
                              .subobject = var_name + "[" + index + "]",
                              .kind = "element",
                              .which = index});
  }
  init.data_type = Type(arr_type);
}

}  // namespace c6502::passes::type_checking
