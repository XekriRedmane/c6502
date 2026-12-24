#include "passes/asm_context.h"

#include <utility>

#include "passes/asm_aliasing.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

const asdl::Int* RuntimeLayout::addr(std::string_view name) const {
  if (name == "SSP") {
    return &ssp;
  }
  if (name == "FP") {
    return &fp;
  }
  if (name == "HARGS") {
    return &hargs;
  }
  if (name == "DPTR") {
    return &dptr;
  }
  return nullptr;
}

std::set<asdl::Int> RuntimeLayout::bytes() const {
  std::set<asdl::Int> out;
  for (const auto& [base, n] : {std::pair{ssp, asdl::Int(2)}, std::pair{fp, asdl::Int(2)},
                                std::pair{dptr, asdl::Int(2)}, std::pair{hargs, hargs_size}}) {
    for (asdl::Int b = base; b < base + n; ++b) {
      out.insert(b);
    }
  }
  return out;
}

bool AsmContext::is_user_zp_global(std::string_view name) const {
  return user_zp->addrs.find(name) != user_zp->addrs.end();
}

const asdl::Int* AsmContext::user_zp_address(std::string_view name) const {
  const auto it = user_zp->addrs.find(name);
  return it == user_zp->addrs.end() ? nullptr : &it->second;
}

const asdl::Int* AsmContext::final_zp_address(std::string_view name) const {
  return user_zp->pinned.contains(name) ? user_zp_address(name) : nullptr;
}

bool AsmContext::always_in_zero_page(std::string_view name) const {
  return is_user_zp_global(name) && !user_zp->pinned.contains(name) &&
         !user_zp->promoted.contains(name) && !user_zp->external.contains(name);
}

bool AsmContext::is_user_zp_byte(asdl::Int addr) const {
  return user_zp->bytes.count(addr) != 0;
}

bool AsmContext::in_pointer_proof(std::string_view name) const {
  return pointer_proof != nullptr &&
         pointer_proof->find(name) != pointer_proof->end();
}

bool AsmContext::returns_nz(std::string_view name) const {
  return nz_returns != nullptr && nz_returns->find(name) != nz_returns->end();
}

const asdl::Int* AsmContext::fixed_address(std::string_view name) const {
  if (fixed == nullptr) {
    return nullptr;
  }
  const auto it = fixed->find(name);
  return it == fixed->end() ? nullptr : &it->second;
}

bool AsmContext::keeps_register(std::string_view name, std::string_view reg) const {
  if (promises == nullptr) {
    return false;
  }
  const auto it = promises->find(name);
  return it != promises->end() && it->second.find(reg) != it->second.end();
}

namespace {

// Returns the function part of the slot symbol `name`, `f` for
// `__zpabi_f__p_0` and for `__local_f__3`, or "" for any other name.
std::string_view slot_function(std::string_view name) {
  const std::string_view prefix = slot_owner_prefix(name);
  // Both `__zpabi_` and `__local_` are 8 characters, and the prefix
  // ends with `__`.
  return prefix.size() > 10 ? prefix.substr(8, prefix.size() - 10) : std::string_view{};
}

}  // namespace

bool AsmContext::may_share_after_link(std::string_view a, std::string_view b) const {
  if (reaches == nullptr) {
    return false;
  }
  // The functions that use the byte: the slot's own and, for a slot of
  // a share, every function of the share.
  const auto users = [&](std::string_view name) {
    NameSet out;
    if (const std::string_view f = slot_function(name); !f.empty()) {
      out.emplace(f);
    }
    if (share_users != nullptr) {
      if (const auto it = share_users->find(name); it != share_users->end()) {
        out.insert(it->second.begin(), it->second.end());
      }
    }
    return out;
  };
  const NameSet ua = users(a);
  const NameSet ub = users(b);
  if (ua.empty() || ub.empty()) {
    return false;
  }
  const auto calls = [&](const std::string& from, const std::string& to) {
    const auto it = reaches->find(from);
    return it != reaches->end() && it->second.contains(to);
  };
  for (const std::string& x : ua) {
    for (const std::string& y : ub) {
      if (x == y || calls(x, y) || calls(y, x)) {
        return false;
      }
    }
  }
  return true;
}

AsmContext AsmContext::with_nz_returns(NameSet names) const {
  AsmContext out = *this;
  out.nz_returns = std::make_shared<const NameSet>(std::move(names));
  return out;
}

AsmContext AsmContext::with_pointer_proof(NameSet names) const {
  AsmContext out = *this;
  out.pointer_proof = std::make_shared<const NameSet>(std::move(names));
  return out;
}

AsmContext AsmContext::with_pointer_proof_of(const asm_ast::Program& prog) const {
  AsmContext out = *this;
  out.pointer_proof = proofs != nullptr ? proofs->of(prog)
                                        : std::make_shared<const NameSet>(unreachable_by_pointer(prog));
  return out;
}

}  // namespace c6502::passes
