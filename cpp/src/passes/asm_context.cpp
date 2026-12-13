#include "passes/asm_context.h"

#include <utility>

#include "passes/asm_aliasing.h"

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
