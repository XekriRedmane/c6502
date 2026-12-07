// What `stage_checks::check` gives `check-captures --got` to write out.
#include "capture.h"
#include "doctest.h"
#include "passes/stage_registry.h"
#include "stage_checks.h"

namespace {

// A record's result and changed arguments, each taken from what the
// check got when they differed, make the record match.
TEST_CASE("stage_checks: a mismatch gives the result and changed arguments it got") {
  const c6502::passes::StageSignature* sig = c6502::passes::find_stage("type_checking");
  REQUIRE(sig != nullptr);
  c6502::capture::Call call;
  call.pass = "type_checking";
  call.args_json = R"({"args": [], "kwargs": {}})";
  call.context_json = R"({"layout":[0,2,4,32,36],"user_zp_globals":[],"user_zp_bytes":[]})";
  call.input =
      "Program([\n"
      "  FunctionDecl(function_decl(\"f\" [\"@0.a\"] Block([\n"
      "    S(Return(Var(\"@0.a\" None)))\n"
      "  ]) FunType([UChar] UChar) Static None [\"\"] false None [] None false))\n"
      "])\n";
  call.output_is_json = true;
  call.mutated_json = R"({"args": {}, "kwargs": {}})";

  c6502::stage_checks::Result r = c6502::stage_checks::check(call, *sig);
  REQUIRE_FALSE(r.matched);
  REQUIRE_FALSE(r.got.empty());
  CHECK(r.got_mutated.empty());
  call.output = r.got;

  r = c6502::stage_checks::check(call, *sig);
  REQUIRE_FALSE(r.matched);
  CHECK(r.mismatch == "the arguments it changed differ");
  REQUIRE_FALSE(r.got_mutated.empty());
  call.mutated_json = r.got_mutated;

  r = c6502::stage_checks::check(call, *sig);
  CHECK(r.matched);
  CHECK(r.tables_error.empty());
}

}  // namespace
