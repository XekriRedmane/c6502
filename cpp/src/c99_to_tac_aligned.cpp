// The automatic objects that have an alignment above 1, part A4 of
// c99_to_tac (src/c99_to_tac_translator.h).
//
// Neither a soft-stack frame nor a zero-page slot is aligned. So a
// function with such objects has one aligned area below its frame, whose
// address is a multiple of the strictest alignment among them
// (`AllocateAligned` in tac.asdl), and each object is at a constant
// offset from that address. docs/calling_conventions.md draws the area.
//
// While the body is translated, it names each object as it would any
// other local. `place_aligned_objects` then rewrites those names as
// accesses through the area's address. It runs after the whole body is
// translated because an object can turn out to need its alignment after
// code that uses it was written, when the program takes its address
// further on.
#include <algorithm>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "c99_to_tac_translator.h"
#include "errors.h"
#include "passes/optimization/var_visit.h"
#include "passes/type_checker.h"
#include "pyrepr.h"

namespace c6502::c99_to_tac {

namespace {

namespace tc = passes::type_checking;

// The bytes of memory from address 0 that no soft stack can use, which
// are zero page and the hardware stack.
constexpr int kBelowStack = 0x200;

bool is_aggregate(const Type& t) {
  return asdl::isa<c99::Array, c99::Structure, c99::Union>(unqualified(t));
}

const std::string* named_object(const tac::Type_instruction& ins) {
  if (const auto* l = std::get_if<tac::IndexedLoad>(&ins)) {
    return &l->name;
  }
  if (const auto* s = std::get_if<tac::IndexedSymbolStore>(&ins)) {
    return &s->name;
  }
  return nullptr;
}

bool never_returns(const tac::Type_instruction& ins) {
  const auto* call = std::get_if<tac::FunctionCall>(&ins);
  return call != nullptr && call->noreturn;
}

}  // namespace

// Records the automatic object `name` of type `t`, whose declaration has
// the alignment specifier `specified`, or 0 for none, when its alignment
// is above 1.
//
// An array, a struct, or a union goes in the aligned area. A scalar goes
// there only if the program sees its address (`note_seen`), since
// nothing else shows where it is. A parameter is where the caller put
// it, and it's copied into the area only if the program sees its
// address.
void Translator::note_aligned(const std::string& name, const Type& t, asdl::Int specified,
                              bool is_param) {
  const asdl::Int align = std::max(specified, tc::alignof_type(t, types));
  if (align <= 1 || find_aligned(name) != nullptr) {
    return;
  }
  aligned_objects.push_back(AlignedObject{
      .name = name,
      .type = t,
      .align = align,
      .in_area = !is_param && is_aggregate(t),
      .is_param = is_param,
  });
}

// Records that the program sees the address of the object `name`. A
// temporary that holds a struct or union, such as the result of `?:`,
// has no declaration, so it's recorded here.
void Translator::note_seen(const std::string& name) {
  if (name.starts_with('%')) {
    note_aligned(name, symbols.at(name).type, 0, false);
  }
  if (AlignedObject* object = find_aligned(name)) {
    object->in_area = true;
  }
}

Translator::AlignedObject* Translator::find_aligned(std::string_view name) {
  const auto it = std::find_if(aligned_objects.begin(), aligned_objects.end(),
                               [&](const AlignedObject& o) { return o.name == name; });
  return it != aligned_objects.end() ? &*it : nullptr;
}

bool Translator::in_aligned_area(std::string_view name) const {
  return std::any_of(aligned_objects.begin(), aligned_objects.end(),
                     [&](const AlignedObject& o) { return o.in_area && o.name == name; });
}

// Gives the objects of `aligned_objects` that belong in the aligned area
// of the function `fn` their places there, and returns `body` with the
// allocation in front of it and with every access to one of them made
// through the area's address. Returns `body` itself when it uses none.
//
// The objects are in the order `note_aligned` recorded them, each at the
// next multiple of its alignment. That's the parameters, then the
// declared objects in the order of their declarations, with a temporary
// where the program first sees its address.
Instrs Translator::place_aligned_objects(const std::string& fn, Instrs body) {
  std::set<std::string_view> used;
  for (const tac::Type_instruction& ins : body) {
    for (const Val* v : passes::vals_in(ins)) {
      if (const auto* var = std::get_if<tac::Var>(v)) {
        used.insert(var->name);
      }
    }
    if (const std::string* name = named_object(ins)) {
      used.insert(*name);
    }
  }
  struct Place {
    asdl::Int offset = 0;
    Type type;
  };
  std::map<std::string, Place, std::less<>> places;
  std::vector<const AlignedObject*> params;
  asdl::Int size = 0;
  asdl::Int align = 1;
  for (const AlignedObject& o : aligned_objects) {
    if (!o.in_area || !used.contains(o.name)) {
      continue;
    }
    const asdl::Int offset = (size + o.align - 1) / o.align * o.align;
    places.insert_or_assign(o.name, Place{.offset = offset, .type = o.type});
    size = offset + sizeof_c99(o.type, types);
    align = std::max(align, o.align);
    if (o.is_param) {
      params.push_back(&o);
    }
  }
  if (places.empty()) {
    return body;
  }
  if (std::max(align, asdl::Int(kBelowStack)) + size > 0x10000) {
    throw CompileError(
        "AlignmentError",
        "the automatic objects of " + pyrepr::string(fn) + " that have an alignment above 1 take " +
            asdl::int_to_string(size) + " bytes, and the strictest alignment among them is " +
            asdl::int_to_string(align) +
            ". No address in the 6502's 64K that is a multiple of it, and above the zero page and "
            "the hardware stack, has that many bytes from it to the end of memory. Make the "
            "objects smaller or their alignments weaker");
  }

  const tac::Var saved = temp_var(Type{c99::UInt{}});
  const tac::Var area = temp_var(Type{c99::Pointer{.referenced_type = c99::UChar{}}});
  Instrs out;
  out.push_back(tac::SaveStackPointer{.dst = saved});
  out.push_back(tac::AllocateAligned{.bytes = size, .alignment = align, .dst = area});

  const auto address = [&](const Place& place) -> Val {
    return add_offset(area, place.offset, c99::UChar{}, out);
  };
  const auto store = [&](const Val& src, const Place& place) {
    const Val to = address(place);
    if (copy_by_loop(place.type, false, true)) {
      emit_copy_bytes(CopyPlace{.ptr = to}, CopyPlace{.name = std::get<tac::Var>(src).name},
                      sizeof_c99(unqualified(place.type), types), is_volatile_quals(place.type), out);
      return;
    }
    out.push_back(
        tac::Store{.src = src, .dst_ptr = to, .is_volatile = is_volatile_quals(place.type)});
  };
  const auto place_of = [&](const Val& v) -> const Place* {
    const auto* var = std::get_if<tac::Var>(&v);
    const auto it = var != nullptr ? places.find(var->name) : places.end();
    return it != places.end() ? &it->second : nullptr;
  };

  for (const AlignedObject* p : params) {
    store(tac::Var{.name = p->name}, places.at(p->name));
  }
  for (tac::Type_instruction& ins : body) {
    // An instruction that names an object as memory becomes one that goes
    // through a pointer. Its other operands can be objects of the area
    // too, which the rest of the loop rewrites.
    if (const auto* g = std::get_if<tac::GetAddress>(&ins)) {
      if (const Place* place = place_of(g->operand)) {
        if (place->offset == 0) {
          ins = tac::Copy{.src = area, .dst = Val(g->dst)};
        } else {
          ins = tac::Binary{.op = tac::Add{},
                            .src1 = area,
                            .src2 = tac_const_val(c99::Int{}, place->offset),
                            .dst = Val(g->dst)};
        }
      }
    }
    if (const std::string* name = named_object(ins)) {
      const auto it = places.find(*name);
      if (it != places.end()) {
        // The index is 0, since the only accesses by name of an automatic
        // object are those of a whole volatile scalar
        // (`read_volatile_var`, `write_volatile_var`).
        const Val at = address(it->second);
        if (const auto* l = std::get_if<tac::IndexedLoad>(&ins)) {
          ins = tac::Load{.src_ptr = at, .dst = Val(l->dst), .is_volatile = l->is_volatile};
        } else {
          const auto& s = std::get<tac::IndexedSymbolStore>(ins);
          ins = tac::Store{.src = Val(s.src), .dst_ptr = at, .is_volatile = s.is_volatile};
        }
      }
    }
    std::map<std::string, tac::Var, std::less<>> read;
    if (auto rewritten = passes::rewrite_uses_in(ins, [&](const Val& v) -> std::optional<Val> {
          const Place* place = place_of(v);
          if (place == nullptr) {
            return std::nullopt;
          }
          const std::string& name = std::get<tac::Var>(v).name;
          auto it = read.find(name);
          if (it == read.end()) {
            it = read.emplace(name, load_value(address(*place), place->type, out)).first;
          }
          return it->second;
        })) {
      ins = std::move(*rewritten);
    }
    std::optional<std::pair<tac::Var, const Place*>> written;
    for (const Val* v : passes::vals_in(ins)) {
      if (const Place* place = place_of(*v)) {
        const tac::Var temp = temp_var(place->type);
        const_cast<Val&>(*v) = temp;
        written = {temp, place};
      }
    }
    // A return gives the area back. The code after a call that never
    // returns isn't reached, and the passes that look for the `Ret` right
    // after such a call find it there.
    if (std::holds_alternative<tac::Ret>(ins) && !never_returns(out.back())) {
      out.push_back(tac::RestoreStackPointer{.src = saved});
    }
    // `x = e` stores the value itself, with no temporary.
    const auto* copy = std::get_if<tac::Copy>(&ins);
    if (copy != nullptr && written) {
      store(copy->src, *written->second);
      continue;
    }
    out.push_back(std::move(ins));
    if (written) {
      store(written->first, *written->second);
    }
  }
  return out;
}

}  // namespace c6502::c99_to_tac
