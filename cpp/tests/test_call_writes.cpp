// The call summaries of call_writes.h, and the alias query's answers
// for a call of a function that has one.
#include <memory>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "errors.h"
#include "passes/asm_aliasing.h"
#include "passes/asm_context.h"
#include "passes/call_writes.h"

namespace ir = c6502::asm_ast;
using namespace c6502::passes;

namespace {

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kM = ir::Data{.name = "m", .offset = 0};
const ir::Type_operand kO = ir::Data{.name = "o", .offset = 0};

ir::Type_top_level function_of(std::string name, std::vector<ir::Type_instruction> body) {
  return ir::Function{.name = std::move(name), .is_global = true, .instructions = std::move(body)};
}

ir::Type_instruction store(ir::Type_operand dst) { return ir::Mov{.src = kA, .dst = std::move(dst)}; }

const MemLoc kStack{.kind = MemLoc::Kind::kHardwareStack};

MemLoc byte(ir::Type_operand op) { return MemLoc{.kind = MemLoc::Kind::kOperand, .op = std::move(op)}; }

}  // namespace

TEST_CASE("call_writes: a function writes its own stores, its callees', and the return address") {
  const ir::Program prog{.top_level = {
                             function_of("g", {store(kM), ir::Call{.name = "h"}, ir::Return{}}),
                             function_of("h", {store(kO), ir::Return{}}),
                             function_of("k", {ir::Jump{.target = "h"}}),
                         }};
  const CallWrites w = call_writes(prog, {});
  CHECK(w.at("g") == std::vector<MemLoc>{kStack, byte(kM), byte(kO)});
  CHECK(w.at("h") == std::vector<MemLoc>{kStack, byte(kO)});
  // A tail call writes what the function it jumps to writes.
  CHECK(w.at("k") == std::vector<MemLoc>{kStack, byte(kO)});
}

TEST_CASE("call_writes: an indexed store may write any byte of its object") {
  const ir::Program prog{.top_level = {function_of(
                             "g", {store(ir::IndexedData{.name = "tab", .offset = 3, .index = ir::X{}}), ir::Return{}})}};
  CHECK(call_writes(prog, {}).at("g") ==
        std::vector<MemLoc>{kStack, MemLoc{.kind = MemLoc::Kind::kObject, .op = ir::Data{.name = "tab", .offset = 0}}});
}

TEST_CASE("call_writes: a function that reaches code or bytes the summary can't see has none") {
  const ir::Program prog{.top_level = {
                             function_of("frame", {store(ir::Frame{.offset = 3}), ir::Return{}}),
                             function_of("pointer", {store(ir::IndirectZpY{.address = 0x80}), ir::Return{}}),
                             function_of("outside", {ir::Call{.name = "elsewhere"}, ir::Return{}}),
                             function_of("indirect", {ir::JumpIndirect{.src = kM}}),
                             function_of("caller", {ir::Call{.name = "pointer"}, ir::Return{}}),
                         }};
  const CallWrites w = call_writes(prog, {});
  CHECK(w.empty());
}

TEST_CASE("call_writes: a call of a function that never returns adds nothing") {
  const ir::Program prog{.top_level = {
                             function_of("g", {ir::Call{.name = "abort"}, ir::Return{}}),
                         }};
  CHECK(call_writes(prog, {}).empty());
  CHECK(call_writes(prog, {"abort"}).at("g") == std::vector<MemLoc>{kStack});
}

TEST_CASE("call_writes: functions that call each other share their writes") {
  const ir::Program prog{.top_level = {
                             function_of("g", {store(kM), ir::Call{.name = "h"}, ir::Return{}}),
                             function_of("h", {store(kO), ir::Call{.name = "g"}, ir::Return{}}),
                         }};
  const CallWrites w = call_writes(prog, {});
  CHECK(w.at("g") == std::vector<MemLoc>{kStack, byte(kM), byte(kO)});
  CHECK(w.at("h") == std::vector<MemLoc>{kStack, byte(kO), byte(kM)});
}

TEST_CASE("call_writes: the alias query takes a direct call to write only its summary's bytes") {
  const ir::Program prog{.top_level = {function_of("g", {store(kM), ir::Return{}})}};
  const CallWrites w = call_writes(prog, {});
  const AsmContext ctx;
  const MemLoc g{.kind = MemLoc::Kind::kCallWrite, .op = ir::Data{.name = "g", .offset = 0}};
  const MemLoc other{.kind = MemLoc::Kind::kCallWrite, .op = ir::Data{.name = "f", .offset = 0}};
  const MayAliasOptions with{.call_writes = &w};
  CHECK(may_alias(g, kM, ctx, with));
  CHECK(!may_alias(g, kO, ctx, with));
  CHECK(!may_alias(g, ir::ZP{.address = 0x90, .offset = 0}, ctx, with));
  // Without the summaries, or for a function with none, a call may
  // write any byte.
  CHECK(may_alias(g, kO, ctx, {}));
  CHECK(may_alias(other, kO, ctx, with));
}

TEST_CASE("call_writes: a direct call reads no byte of DPTR and may write both") {
  // The dead-store walk takes DPTR's value to die at such a call, so a
  // caller can't keep it across the call even when the callee's summary
  // leaves DPTR alone.
  const ir::Program prog{.top_level = {function_of("g", {store(kM), ir::Return{}})}};
  const CallWrites w = call_writes(prog, {});
  const AsmContext ctx;
  const MayAliasOptions with{.call_writes = &w};
  const MemLoc reads{.kind = MemLoc::Kind::kCallRead, .op = ir::Data{.name = "g", .offset = 0}};
  const MemLoc writes{.kind = MemLoc::Kind::kCallWrite, .op = ir::Data{.name = "g", .offset = 0}};
  for (const ir::Type_operand dptr :
       {ir::Type_operand{ir::Data{.name = "DPTR", .offset = 0}},
        ir::Type_operand{ir::Data{.name = "DPTR", .offset = 1}}}) {
    CHECK(is_call_scratch(dptr));
    CHECK(!may_alias(reads, dptr, ctx, with));
    CHECK(may_alias(writes, dptr, ctx, with));
  }
}

TEST_CASE("call_writes: a parameter byte copied into a local counts as written") {
  // slot_coalescing may later give `__local_g__n` the slot
  // `__zpabi_g__w_0` it copies, and the DEC of the local then writes the
  // slot. `__zpabi_g__w_1`, which g only compares, can't be given a
  // local.
  const ir::Type_operand w0 = ir::Data{.name = "__zpabi_g__w_0", .offset = 0};
  const ir::Type_operand w1 = ir::Data{.name = "__zpabi_g__w_1", .offset = 0};
  const ir::Type_operand n = ir::Data{.name = "__local_g__n", .offset = 0};
  const ir::Program prog{.top_level = {function_of(
                             "g", {ir::Mov{.src = w0, .dst = kA}, store(n), ir::Dec{.dst = n},
                                   ir::Compare{.left = kA, .right = w1}, ir::Return{}})}};
  CHECK(call_writes(prog, {}).at("g") == std::vector<MemLoc>{kStack, byte(w0), byte(n)});
}

TEST_CASE("call_writes: the final code writes no parameter slot that a summary left alone") {
  const ir::Type_operand w0 = ir::Data{.name = "__zpabi_g__w_0", .offset = 0};
  const ir::Program prog{.top_level = {function_of("g", {store(w0), store(kM), ir::Return{}})}};
  CallWrites promised;
  narrow_promises(promised, {{"g", {kStack, byte(w0), byte(kM)}}});
  CHECK_NOTHROW(check_call_writes(prog, promised));
  // A later summary without the slot narrows the promise, and the store
  // breaks it. The store to `m`, which isn't a parameter slot, isn't
  // checked.
  narrow_promises(promised, {{"g", {kStack}}});
  CHECK(promised.at("g") == std::vector<MemLoc>{kStack});
  CHECK_THROWS_AS(check_call_writes(prog, promised), c6502::InternalError);
  // A function with no summary promised nothing.
  CHECK_NOTHROW(check_call_writes(prog, {}));
}

TEST_CASE("call_writes: each argument byte a call reads holds what the caller stored") {
  // main calls mix twice and stores v once, since mix leaves v alone. A
  // store into f's c between the calls may write v's byte after the
  // link, where f and mix never run at once, though the unit put c and v
  // at different addresses.
  const ir::Type_operand v = ir::Data{.name = "__zpabi_mix__v", .offset = 0};
  const ir::Type_operand c = ir::Data{.name = "__zpabi_f__c", .offset = 0};
  const SymbolAddrs slots{{"__zpabi_mix__v", 0x80}, {"__zpabi_f__c", 0x81}};
  const auto program = [&](std::vector<ir::Type_instruction> main_body) {
    return ir::Program{.top_level = {function_of("main", std::move(main_body)),
                                     function_of("mix", {ir::Return{}}),
                                     function_of("f", {ir::Return{}})}};
  };
  AsmContext ctx;
  ctx.reaches = std::make_shared<const Reaches>(
      Reaches{{"main", {"mix", "f"}}, {"mix", {}}, {"f", {}}});
  const ir::Program broken = program({store(v), ir::Call{.name = "mix"}, store(c),
                                      ir::Call{.name = "f"}, ir::Call{.name = "mix"},
                                      ir::Return{}});
  CHECK_THROWS_AS(check_call_args(broken, ctx, slots, {}), c6502::InternalError);
  // Storing c before v leaves v as main stored it at both calls.
  const ir::Program kept = program({store(c), ir::Call{.name = "f"}, store(v),
                                    ir::Call{.name = "mix"}, ir::Call{.name = "mix"},
                                    ir::Return{}});
  CHECK_NOTHROW(check_call_args(kept, ctx, slots, {}));
  // When f calls mix, the linker keeps their bytes apart.
  ctx.reaches = std::make_shared<const Reaches>(
      Reaches{{"main", {"mix", "f"}}, {"mix", {}}, {"f", {"mix"}}});
  const ir::Program apart = program({store(v), ir::Call{.name = "mix"}, store(c),
                                     ir::Call{.name = "mix"}, ir::Return{}});
  CHECK_NOTHROW(check_call_args(apart, ctx, slots, {}));
}

TEST_CASE("call_writes: an argument stored before a jump table reaches a case's call") {
  // main stores mix's v and dispatches on X. The second case calls mix
  // with v as main stored it, and comes back to `.end` through the
  // `JMP mix`, after which main calls mix again.
  const ir::Type_operand v = ir::Data{.name = "__zpabi_mix__v", .offset = 0};
  const SymbolAddrs slots{{"__zpabi_mix__v", 0x80}};
  const ir::Program prog{.top_level = {
                             function_of("main", {store(v),
                                                  ir::JumpTable{.table = ".t",
                                                                .index = "X",
                                                                .targets = {".c0", ".c1"},
                                                                .return_to = ".end"},
                                                  ir::Label{.name = ".c0"}, ir::Return{},
                                                  ir::Label{.name = ".c1"},
                                                  ir::Jump{.target = "mix"},
                                                  ir::Label{.name = ".end"},
                                                  ir::Call{.name = "mix"}, ir::Return{}}),
                             function_of("mix", {ir::Return{}})}};
  AsmContext ctx;
  ctx.reaches = std::make_shared<const Reaches>(Reaches{{"main", {"mix"}}, {"mix", {}}});
  CHECK_NOTHROW(check_call_args(prog, ctx, slots, {}));
}

TEST_CASE("call_writes: a store through a pointer before a call of another unit's function") {
  // f2 stores f1's v, then stores through its own pointer p, which
  // can't hold the address of f1's v, since f1, which another unit
  // defines, doesn't run before the call. A pointer that f2 makes from
  // v's address can.
  const ir::Type_operand v = ir::Data{.name = "__zpabi_f1__v", .offset = 0};
  const SymbolAddrs slots{{"__zpabi_f1__v", 0x80}, {"__zpabi_f2__p", 0x82}};
  const ir::Type_operand through_p = ir::IndirectZpY{.address = 0x82};
  const auto program = [&](std::vector<ir::Type_instruction> before) {
    std::vector<ir::Type_instruction> body = std::move(before);
    body.insert(body.end(), {store(v), store(through_p), ir::Call{.name = "f1"}, ir::Return{}});
    return ir::Program{.top_level = {function_of("f2", std::move(body))}};
  };
  AsmContext ctx;
  ctx.reaches = std::make_shared<const Reaches>(Reaches{{"f2", {"f1"}}});
  CHECK_NOTHROW(check_call_args(program({}), ctx, slots, {}));
  const ir::Type_instruction take = ir::LoadAddress{.src = v, .dst = ir::Data{.name = "__zpabi_f2__p", .offset = 0}};
  CHECK_THROWS_AS(check_call_args(program({take}), ctx, slots, {}), c6502::InternalError);
}

TEST_CASE("call_writes: a store through a pointer before a call of a function that takes its parameter's address") {
  // f2's pointer p, at $82, can't hold the address that f1 takes of its
  // own v, since that address is valid only while f1 runs, and f1 doesn't
  // run before f2 calls it.
  const ir::Type_operand v0 = ir::Data{.name = "__zpabi_f1__v_0", .offset = 0};
  const ir::Type_operand v1 = ir::Data{.name = "__zpabi_f1__v_1", .offset = 0};
  const SymbolAddrs slots{{"__zpabi_f1__v_0", 0x80}, {"__zpabi_f1__v_1", 0x81},
                          {"__zpabi_f2__p", 0x82}};
  const auto address_to = [&](const std::string& pointer) {
    return ir::LoadAddress{.src = v0, .dst = ir::Data{.name = pointer, .offset = 0}};
  };
  const auto program = [&](std::vector<ir::Type_instruction> f3) {
    return ir::Program{
        .top_level = {function_of("f2", {store(v0), store(v1), store(ir::IndirectZpY{.address = 0x82}),
                                         ir::Call{.name = "f1"}, ir::Return{}}),
                      function_of("f1", {address_to("__local_f1__0"), ir::Return{}}),
                      function_of("f3", std::move(f3))}};
  };
  AsmContext ctx;
  ctx.reaches = std::make_shared<const Reaches>(
      Reaches{{"f2", {"f1"}}, {"f1", {}}, {"f3", {}}});
  CHECK_NOTHROW(check_call_args(program({ir::Return{}}), ctx, slots, {}));
  // The address that f3 takes of v's bytes isn't tied to a run of f1, so
  // f2's pointer may hold it.
  CHECK_THROWS_AS(check_call_args(program({address_to("p"), ir::Return{}}), ctx, slots, {}),
                  c6502::InternalError);
}
