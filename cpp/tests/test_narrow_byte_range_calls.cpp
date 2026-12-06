// The calls of `tac_narrow_byte_range` that the Python unit tests make,
// each with the function the test gives the pass, the symbols the call
// read and the SSA names, and what the Python pass returned and
// changed, which the C++ pass must return and change too. They were
// recorded by wrapping the Python passes while
// tests/test_cmp_zero_jump_fold.py, test_and_zero_jump_fold.py,
// test_lnot_jump_fold.py, test_narrow_byte_bitwise.py,
// test_narrow_byte_range.py, test_narrow_widened_arith.py,
// test_flag_compares.py, test_truncate_extend_fold.py, and test_bool.py
// ran, leaving out each call whose record takes more than 15 KB. They
// are the calls through the driver that changed their function or the
// symbols, and every call the tests make of the pass on its own. A test
// that calls the pass several times gives a case for each distinct
// call. A static that a synthetic test gives no initial value, which
// the codec can't read, has a NoInitializer in its place.
//
// Cases (3) to (14) of test_bool.TestPrograms.test_asm_sim leave a
// multiply of an extended constant as it is. The Python pass rewrote it
// around a new extend on every call, which constant folding undid on
// the next round, so the fixed point never settled.
#include "doctest.h"
#include "stage_case.h"

using c6502::testing::check_stage_case;

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%0.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"@0.a.1\", \"@1.b.1\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%0.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%1.1\"))\n"
      "  Binary(Add Var(\"%0.1\") Var(\"%1.1\") Var(\"%2.1\"))\n"
      "  Binary(LeftShift Var(\"%0.1\") Constant(ConstInt(3)) Var(\"%4.1\"))\n"
      "  Binary(Add Var(\"%2.1\") Var(\"%4.1\") Var(\"%5.1\"))\n"
      "  Ret(Var(\"%5.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%0.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%1.1\"))\n"
      "  Binary(Add Var(\"%0.1\") Var(\"%1.1\") Var(\"%2.1\"))\n"
      "  Truncate(Var(\"%0.1\") Var(\"%4.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%4.1.lo0\") Constant(ConstUChar(3)) Var(\"%4.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%4.1.nb0\") Var(\"%4.1\"))\n"
      "  Binary(Add Var(\"%2.1\") Var(\"%4.1\") Var(\"%5.1\"))\n"
      "  Ret(Var(\"%5.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%0.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%4.1.lo0\", \"%4.1.nb0\", \"%5.1\", \"@0.a.1\", \"@1.b.1\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (2)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%10.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%11.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%7.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%12.1\", \"%12.1.ra\", \"%12.1.ra.ra\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%7.1.lo0\", \"%7.1.nb0\", \"%8.1\", \"%8.1.ra\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  Truncate(Constant(ConstInt(1)) Var(\"%7.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%7.1.lo0\") Constant(ConstUChar(1)) Var(\"%7.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%7.1.nb0\") Var(\"%7.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%10.1\"))\n"
      "  Binary(LeftShift Var(\"%10.1\") Constant(ConstInt(2)) Var(\"%11.1\"))\n"
      "  Binary(Add Var(\"%11.1\") Var(\"%7.1\") Var(\"%12.1.ra.ra\"))\n"
      "  Binary(Add Constant(ConstInt(0)) Var(\"%12.1.ra.ra\") Var(\"%12.1\"))\n"
      "  Ret(Var(\"%12.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  Truncate(Constant(ConstInt(1)) Var(\"%7.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%7.1.lo0\") Constant(ConstUChar(1)) Var(\"%7.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%7.1.nb0\") Var(\"%7.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%10.1\"))\n"
      "  Truncate(Var(\"%10.1\") Var(\"%11.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%11.1.lo0\") Constant(ConstUChar(2)) Var(\"%11.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%11.1.nb0\") Var(\"%11.1\"))\n"
      "  Binary(Add Var(\"%11.1\") Var(\"%7.1\") Var(\"%12.1.ra.ra\"))\n"
      "  Binary(Add Constant(ConstInt(0)) Var(\"%12.1.ra.ra\") Var(\"%12.1\"))\n"
      "  Ret(Var(\"%12.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%10.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%11.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%7.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%11.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%11.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.lo0\", \"%11.1.nb0\", \"%12.1\", \"%12.1.ra\", \"%12.1.ra.ra\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%7.1.lo0\", \"%7.1.nb0\", \"%8.1\", \"%8.1.ra\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (3)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%13.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%14.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  Binary(LeftShift Constant(ConstUChar(0)) Constant(ConstUChar(1)) Var(\"%8.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%8.1.nb0\") Var(\"%8.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%13.1\"))\n"
      "  Binary(LeftShift Var(\"%13.1\") Constant(ConstInt(2)) Var(\"%14.1\"))\n"
      "  Binary(Add Var(\"%14.1\") Var(\"%8.1\") Var(\"%15.1.ra\"))\n"
      "  Binary(Multiply Var(\"%13.1\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Var(\"%20.1\") Var(\"%15.1.ra\") Var(\"%21.1.ra\"))\n"
      "  Binary(Add Var(\"%21.1.ra\") Constant(ConstInt(1)) Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  Binary(LeftShift Constant(ConstUChar(0)) Constant(ConstUChar(1)) Var(\"%8.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%8.1.nb0\") Var(\"%8.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%13.1\"))\n"
      "  Truncate(Var(\"%13.1\") Var(\"%14.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%14.1.lo0\") Constant(ConstUChar(2)) Var(\"%14.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%14.1.nb0\") Var(\"%14.1\"))\n"
      "  Binary(Add Var(\"%14.1\") Var(\"%8.1\") Var(\"%15.1.ra\"))\n"
      "  Binary(Multiply Var(\"%13.1\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Var(\"%20.1\") Var(\"%15.1.ra\") Var(\"%21.1.ra\"))\n"
      "  Binary(Add Var(\"%21.1.ra\") Constant(ConstInt(1)) Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%13.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%14.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%14.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%14.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (4)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%14.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.nw0\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  Binary(LeftShift Constant(ConstUChar(1)) Constant(ConstUChar(2)) Var(\"%14.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%14.1.nb0\") Var(\"%14.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw0\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw0\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Var(\"%20.1\") Var(\"%14.1\") Var(\"%21.1.ra.ra\"))\n"
      "  Binary(Add Var(\"%21.1.ra.ra\") Constant(ConstInt(0)) Var(\"%21.1.ra\"))\n"
      "  Binary(Add Var(\"%21.1.ra\") Constant(ConstInt(1)) Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  Binary(LeftShift Constant(ConstUChar(1)) Constant(ConstUChar(2)) Var(\"%14.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%14.1.nb0\") Var(\"%14.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw0\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw0\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Var(\"%20.1\") Var(\"%14.1\") Var(\"%21.1.ra.ra\"))\n"
      "  Binary(Add Var(\"%21.1.ra.ra\") Constant(ConstInt(0)) Var(\"%21.1.ra\"))\n"
      "  Binary(Add Var(\"%21.1.ra\") Constant(ConstInt(1)) Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (5)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo7\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw7\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo8\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw8\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo9\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw9\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo10\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw10\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.lo10\", \"%17.1.lo2\", \"%17.1.lo3\", \"%17.1.lo4\", \"%17.1.lo5\", \"%17.1.lo6\", \"%17.1.lo7\", \"%17.1.lo8\", \"%17.1.lo9\", \"%17.1.nw0\", \"%17.1.nw1\", \"%17.1.nw10\", \"%17.1.nw2\", \"%17.1.nw3\", \"%17.1.nw4\", \"%17.1.nw5\", \"%17.1.nw6\", \"%17.1.nw7\", \"%17.1.nw8\", \"%17.1.nw9\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw10\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw10\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw10\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw10\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (6)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo7\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw7\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo8\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw8\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo9\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw9\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.lo2\", \"%17.1.lo3\", \"%17.1.lo4\", \"%17.1.lo5\", \"%17.1.lo6\", \"%17.1.lo7\", \"%17.1.lo8\", \"%17.1.lo9\", \"%17.1.nw0\", \"%17.1.nw1\", \"%17.1.nw2\", \"%17.1.nw3\", \"%17.1.nw4\", \"%17.1.nw5\", \"%17.1.nw6\", \"%17.1.nw7\", \"%17.1.nw8\", \"%17.1.nw9\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw9\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw9\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw9\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw9\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (7)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo7\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw7\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo8\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw8\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.lo2\", \"%17.1.lo3\", \"%17.1.lo4\", \"%17.1.lo5\", \"%17.1.lo6\", \"%17.1.lo7\", \"%17.1.lo8\", \"%17.1.nw0\", \"%17.1.nw1\", \"%17.1.nw2\", \"%17.1.nw3\", \"%17.1.nw4\", \"%17.1.nw5\", \"%17.1.nw6\", \"%17.1.nw7\", \"%17.1.nw8\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw8\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw8\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw8\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw8\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (8)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo7\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw7\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.lo2\", \"%17.1.lo3\", \"%17.1.lo4\", \"%17.1.lo5\", \"%17.1.lo6\", \"%17.1.lo7\", \"%17.1.nw0\", \"%17.1.nw1\", \"%17.1.nw2\", \"%17.1.nw3\", \"%17.1.nw4\", \"%17.1.nw5\", \"%17.1.nw6\", \"%17.1.nw7\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw7\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw7\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw7\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw7\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (9)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw6\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.lo2\", \"%17.1.lo3\", \"%17.1.lo4\", \"%17.1.lo5\", \"%17.1.lo6\", \"%17.1.nw0\", \"%17.1.nw1\", \"%17.1.nw2\", \"%17.1.nw3\", \"%17.1.nw4\", \"%17.1.nw5\", \"%17.1.nw6\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw6\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw6\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw6\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw6\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (10)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw5\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.lo2\", \"%17.1.lo3\", \"%17.1.lo4\", \"%17.1.lo5\", \"%17.1.nw0\", \"%17.1.nw1\", \"%17.1.nw2\", \"%17.1.nw3\", \"%17.1.nw4\", \"%17.1.nw5\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw5\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw5\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw5\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw5\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (11)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw4\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.lo2\", \"%17.1.lo3\", \"%17.1.lo4\", \"%17.1.nw0\", \"%17.1.nw1\", \"%17.1.nw2\", \"%17.1.nw3\", \"%17.1.nw4\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw4\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw4\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw4\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw4\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (12)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw3\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.lo2\", \"%17.1.lo3\", \"%17.1.nw0\", \"%17.1.nw1\", \"%17.1.nw2\", \"%17.1.nw3\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw3\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw3\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw3\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw3\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (13)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw2\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.lo2\", \"%17.1.nw0\", \"%17.1.nw1\", \"%17.1.nw2\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw2\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw2\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw2\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw2\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (14)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.lo1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1.nw1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%14.1.lo0\", \"%14.1.nb0\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%17.1.lo0\", \"%17.1.lo1\", \"%17.1.nw0\", \"%17.1.nw1\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%21.1.ra.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw1\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw1\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%17.1.nw1\"))\n"
      "  Binary(Multiply Var(\"%17.1.nw1\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Constant(ConstInt(5)) Var(\"%20.1\") Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (15)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%3.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%7.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%10.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%11.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%12.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%10.1\", \"%11.1\", \"%12.1\", \"%13.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%9.1\", \"@1.t.1\", \"@2.f.1\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%2.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%3.1\"))\n"
      "  Binary(LeftShift Var(\"%3.1\") Constant(ConstInt(1)) Var(\"%4.1\"))\n"
      "  Binary(Add Var(\"%2.1\") Var(\"%4.1\") Var(\"%5.1\"))\n"
      "  FunctionCall(\"odd\" [Constant(ConstInt(3))] Var(\"%6.1\") false false)\n"
      "  ZeroExtend(Var(\"%6.1\") Var(\"%7.1\"))\n"
      "  Binary(LeftShift Var(\"%7.1\") Constant(ConstInt(2)) Var(\"%8.1\"))\n"
      "  Binary(Add Var(\"%5.1\") Var(\"%8.1\") Var(\"%9.1\"))\n"
      "  FunctionCall(\"odd\" [Constant(ConstInt(4))] Var(\"%10.1\") false false)\n"
      "  ZeroExtend(Var(\"%10.1\") Var(\"%11.1\"))\n"
      "  Binary(LeftShift Var(\"%11.1\") Constant(ConstInt(3)) Var(\"%12.1\"))\n"
      "  Binary(Add Var(\"%9.1\") Var(\"%12.1\") Var(\"%13.1\"))\n"
      "  Ret(Var(\"%13.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%2.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%3.1\"))\n"
      "  Truncate(Var(\"%3.1\") Var(\"%4.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%4.1.lo0\") Constant(ConstUChar(1)) Var(\"%4.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%4.1.nb0\") Var(\"%4.1\"))\n"
      "  Binary(Add Var(\"%2.1\") Var(\"%4.1\") Var(\"%5.1\"))\n"
      "  FunctionCall(\"odd\" [Constant(ConstInt(3))] Var(\"%6.1\") false false)\n"
      "  ZeroExtend(Var(\"%6.1\") Var(\"%7.1\"))\n"
      "  Binary(LeftShift Var(\"%7.1\") Constant(ConstInt(2)) Var(\"%8.1\"))\n"
      "  Binary(Add Var(\"%5.1\") Var(\"%8.1\") Var(\"%9.1\"))\n"
      "  FunctionCall(\"odd\" [Constant(ConstInt(4))] Var(\"%10.1\") false false)\n"
      "  ZeroExtend(Var(\"%10.1\") Var(\"%11.1\"))\n"
      "  Binary(LeftShift Var(\"%11.1\") Constant(ConstInt(3)) Var(\"%12.1\"))\n"
      "  Binary(Add Var(\"%9.1\") Var(\"%12.1\") Var(\"%13.1\"))\n"
      "  Ret(Var(\"%13.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%3.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%7.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%10.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%11.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%12.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%10.1\", \"%11.1\", \"%12.1\", \"%13.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%4.1.lo0\", \"%4.1.nb0\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%9.1\", \"@1.t.1\", \"@2.f.1\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (16)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%3.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"@0.x.1\", \"@1.b.1\", \"@2.z.1\", \"@3.c.1\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%3.1\"))\n"
      "  Binary(LeftShift Var(\"%3.1\") Constant(ConstInt(1)) Var(\"%4.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%5.1\"))\n"
      "  Binary(Add Var(\"%4.1\") Var(\"%5.1\") Var(\"%6.1\"))\n"
      "  Ret(Var(\"%6.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%3.1\"))\n"
      "  Truncate(Var(\"%3.1\") Var(\"%4.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%4.1.lo0\") Constant(ConstUChar(1)) Var(\"%4.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%4.1.nb0\") Var(\"%4.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%5.1\"))\n"
      "  Binary(Add Var(\"%4.1\") Var(\"%5.1\") Var(\"%6.1\"))\n"
      "  Ret(Var(\"%6.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%3.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%4.1.lo0\", \"%4.1.nb0\", \"%5.1\", \"%6.1\", \"@0.x.1\", \"@1.b.1\", \"@2.z.1\", \"@3.c.1\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (17)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%3.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@1.old.1\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%2.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%3.1\"))\n"
      "  Binary(LeftShift Var(\"%3.1\") Constant(ConstInt(1)) Var(\"%4.1\"))\n"
      "  Binary(Add Var(\"%4.1\") Var(\"%2.1\") Var(\"%5.1\"))\n"
      "  Ret(Var(\"%5.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%2.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%3.1\"))\n"
      "  Truncate(Var(\"%3.1\") Var(\"%4.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%4.1.lo0\") Constant(ConstUChar(1)) Var(\"%4.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%4.1.nb0\") Var(\"%4.1\"))\n"
      "  Binary(Add Var(\"%4.1\") Var(\"%2.1\") Var(\"%5.1\"))\n"
      "  Ret(Var(\"%5.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%3.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%4.1.lo0\", \"%4.1.nb0\", \"%5.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@1.old.1\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (18)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%5.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"@0.x.1\", \"@1.y.1\", \"@2.a.1\", \"@3.b.1\"]}}}",
      "Function(\"main\" true [] [\n"
      "  Binary(NotEqual Constant(ConstChar(-1)) Constant(ConstChar(0)) Var(\"%4.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%5.1\"))\n"
      "  Binary(LeftShift Var(\"%5.1\") Constant(ConstInt(1)) Var(\"%6.1\"))\n"
      "  ZeroExtend(Var(\"%4.1\") Var(\"%7.1\"))\n"
      "  Binary(Add Var(\"%6.1\") Var(\"%7.1\") Var(\"%8.1\"))\n"
      "  Ret(Var(\"%8.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  Binary(NotEqual Constant(ConstChar(-1)) Constant(ConstChar(0)) Var(\"%4.1\"))\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%5.1\"))\n"
      "  Truncate(Var(\"%5.1\") Var(\"%6.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%6.1.lo0\") Constant(ConstUChar(1)) Var(\"%6.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%6.1.nb0\") Var(\"%6.1\"))\n"
      "  ZeroExtend(Var(\"%4.1\") Var(\"%7.1\"))\n"
      "  Binary(Add Var(\"%6.1\") Var(\"%7.1\") Var(\"%8.1\"))\n"
      "  Ret(Var(\"%8.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%5.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%6.1.lo0\", \"%6.1.nb0\", \"%7.1\", \"%8.1\", \"@0.x.1\", \"@1.y.1\", \"@2.a.1\", \"@3.b.1\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (19)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%7.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%9.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%10.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%11.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%12.1\", \"%12.1.ra\", \"%12.1.ra.ra\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.ra\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%6.1\"))\n"
      "  Binary(LeftShift Var(\"%6.1\") Constant(ConstInt(1)) Var(\"%7.1\"))\n"
      "  Binary(Equal Constant(ConstUChar(1)) Constant(ConstUChar(0)) Var(\"%9.1\"))\n"
      "  ZeroExtend(Var(\"%9.1\") Var(\"%10.1\"))\n"
      "  Binary(LeftShift Var(\"%10.1\") Constant(ConstInt(2)) Var(\"%11.1\"))\n"
      "  Binary(Add Var(\"%11.1\") Var(\"%7.1\") Var(\"%12.1.ra.ra\"))\n"
      "  Binary(Add Var(\"%12.1.ra.ra\") Constant(ConstInt(0)) Var(\"%12.1.ra\"))\n"
      "  Binary(Add Var(\"%12.1.ra\") Constant(ConstInt(0)) Var(\"%12.1\"))\n"
      "  Ret(Var(\"%12.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(1)) Var(\"%6.1\"))\n"
      "  Truncate(Var(\"%6.1\") Var(\"%7.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%7.1.lo0\") Constant(ConstUChar(1)) Var(\"%7.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%7.1.nb0\") Var(\"%7.1\"))\n"
      "  Binary(Equal Constant(ConstUChar(1)) Constant(ConstUChar(0)) Var(\"%9.1\"))\n"
      "  ZeroExtend(Var(\"%9.1\") Var(\"%10.1\"))\n"
      "  Binary(LeftShift Var(\"%10.1\") Constant(ConstInt(2)) Var(\"%11.1\"))\n"
      "  Binary(Add Var(\"%11.1\") Var(\"%7.1\") Var(\"%12.1.ra.ra\"))\n"
      "  Binary(Add Var(\"%12.1.ra.ra\") Constant(ConstInt(0)) Var(\"%12.1.ra\"))\n"
      "  Binary(Add Var(\"%12.1.ra\") Constant(ConstInt(0)) Var(\"%12.1\"))\n"
      "  Ret(Var(\"%12.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%7.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%9.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%10.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%11.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%7.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%7.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%12.1\", \"%12.1.ra\", \"%12.1.ra.ra\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%7.1.lo0\", \"%7.1.nb0\", \"%8.1\", \"%8.1.ra\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_bool.TestPrograms.test_asm_sim (20)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%7.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%12.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%13.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%14.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%7.1\"))\n"
      "  Binary(LeftShift Var(\"%7.1\") Constant(ConstInt(1)) Var(\"%8.1\"))\n"
      "  Binary(BitwiseOr Constant(ConstUChar(0)) Constant(ConstUChar(4)) Var(\"%11.1.n0\"))\n"
      "  Binary(NotEqual Var(\"%11.1.n0\") Constant(ConstUChar(0)) Var(\"%12.1\"))\n"
      "  ZeroExtend(Var(\"%12.1\") Var(\"%13.1\"))\n"
      "  Binary(LeftShift Var(\"%13.1\") Constant(ConstInt(2)) Var(\"%14.1\"))\n"
      "  Binary(Add Var(\"%14.1\") Var(\"%8.1\") Var(\"%15.1.ra\"))\n"
      "  Binary(Multiply Var(\"%13.1\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Var(\"%20.1\") Var(\"%15.1.ra\") Var(\"%21.1.ra\"))\n"
      "  Binary(Add Var(\"%21.1.ra\") Constant(ConstInt(1)) Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "Function(\"main\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(0)) Var(\"%7.1\"))\n"
      "  Truncate(Var(\"%7.1\") Var(\"%8.1.lo0\"))\n"
      "  Binary(LeftShift Var(\"%8.1.lo0\") Constant(ConstUChar(1)) Var(\"%8.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%8.1.nb0\") Var(\"%8.1\"))\n"
      "  Binary(BitwiseOr Constant(ConstUChar(0)) Constant(ConstUChar(4)) Var(\"%11.1.n0\"))\n"
      "  Binary(NotEqual Var(\"%11.1.n0\") Constant(ConstUChar(0)) Var(\"%12.1\"))\n"
      "  ZeroExtend(Var(\"%12.1\") Var(\"%13.1\"))\n"
      "  Binary(LeftShift Var(\"%13.1\") Constant(ConstInt(2)) Var(\"%14.1\"))\n"
      "  Binary(Add Var(\"%14.1\") Var(\"%8.1\") Var(\"%15.1.ra\"))\n"
      "  Binary(Multiply Var(\"%13.1\") Constant(ConstInt(0)) Var(\"%17.1\"))\n"
      "  Binary(NotEqual Var(\"%17.1\") Constant(ConstInt(0)) Var(\"%18.1\"))\n"
      "  ZeroExtend(Var(\"%18.1\") Var(\"%19.1\"))\n"
      "  Binary(LeftShift Var(\"%19.1\") Constant(ConstInt(3)) Var(\"%20.1\"))\n"
      "  Binary(Add Var(\"%20.1\") Var(\"%15.1.ra\") Var(\"%21.1.ra\"))\n"
      "  Binary(Add Var(\"%21.1.ra\") Constant(ConstInt(1)) Var(\"%21.1\"))\n"
      "  Ret(Var(\"%21.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"%7.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%12.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%13.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%14.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%17.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%18.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%19.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%20.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%11.1\", \"%11.1.n0\", \"%12.1\", \"%13.1\", \"%14.1\", \"%15.1\", \"%15.1.ra\", \"%16.1\", \"%17.1\", \"%18.1\", \"%19.1\", \"%2.1\", \"%20.1\", \"%21.1\", \"%21.1.ra\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%8.1.lo0\", \"%8.1.nb0\", \"%9.1\", \"@0.b.1\", \"@0.b.2\", \"@0.b.3\", \"@0.b.4\", \"@0.b.5\", \"@1.r.1\", \"@1.r.2\", \"@1.r.3\", \"@1.r.4\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestLowerings.test_byte_divide_is_inline (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"@0.x\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%0.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%1.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"@0.x\"]}}}",
      "Function(\"f\" true [\"@0.x\"] [\n"
      "  ZeroExtend(Var(\"@0.x\") Var(\"%0.1\"))\n"
      "  Binary(Divide Var(\"%0.1\") Constant(ConstInt(20)) Var(\"%1.1\"))\n"
      "  Truncate(Var(\"%1.1\") Var(\"%2.1\"))\n"
      "  Ret(Var(\"%2.1\"))\n"
      "])\n",
      "Function(\"f\" true [\"@0.x\"] [\n"
      "  ZeroExtend(Var(\"@0.x\") Var(\"%0.1\"))\n"
      "  Binary(Divide Var(\"@0.x\") Constant(ConstUChar(20)) Var(\"%1.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%1.1.nb0\") Var(\"%1.1\"))\n"
      "  Truncate(Var(\"%1.1\") Var(\"%2.1\"))\n"
      "  Ret(Var(\"%2.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"@0.x\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%0.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%1.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%1.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%1.1.nb0\", \"%2.1\", \"@0.x\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestLowerings.test_divide_and_remainder_share_one_loop (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"@0.x\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%0.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%1.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%5.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UInt\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%9.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UInt\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%10.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%9.1\", \"@0.x\", \"@1.c.1\", \"@2.r.1\"]}}}",
      "Function(\"f\" true [\"@0.x\"] [\n"
      "  ZeroExtend(Var(\"@0.x\") Var(\"%0.1\"))\n"
      "  Binary(Modulo Var(\"%0.1\") Constant(ConstInt(20)) Var(\"%1.1\"))\n"
      "  Truncate(Var(\"%1.1\") Var(\"%2.1\"))\n"
      "  Binary(Divide Var(\"%0.1\") Constant(ConstInt(20)) Var(\"%4.1\"))\n"
      "  Truncate(Var(\"%4.1\") Var(\"%5.1\"))\n"
      "  ZeroExtend(Var(\"%2.1\") Var(\"%7.1\"))\n"
      "  ZeroExtend(Var(\"%5.1\") Var(\"%8.1\"))\n"
      "  Binary(LeftShift Var(\"%8.1\") Constant(ConstInt(8)) Var(\"%9.1\"))\n"
      "  Binary(BitwiseOr Var(\"%7.1\") Var(\"%9.1\") Var(\"%10.1\"))\n"
      "  Ret(Var(\"%10.1\"))\n"
      "])\n",
      "Function(\"f\" true [\"@0.x\"] [\n"
      "  ZeroExtend(Var(\"@0.x\") Var(\"%0.1\"))\n"
      "  Binary(Modulo Var(\"@0.x\") Constant(ConstUChar(20)) Var(\"%1.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%1.1.nb0\") Var(\"%1.1\"))\n"
      "  Truncate(Var(\"%1.1\") Var(\"%2.1\"))\n"
      "  Binary(Divide Var(\"@0.x\") Constant(ConstUChar(20)) Var(\"%4.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%4.1.nb0\") Var(\"%4.1\"))\n"
      "  Truncate(Var(\"%4.1\") Var(\"%5.1\"))\n"
      "  ZeroExtend(Var(\"%2.1\") Var(\"%7.1\"))\n"
      "  ZeroExtend(Var(\"%5.1\") Var(\"%8.1\"))\n"
      "  Binary(LeftShift Var(\"%8.1\") Constant(ConstInt(8)) Var(\"%9.1\"))\n"
      "  Binary(BitwiseOr Var(\"%7.1\") Var(\"%9.1\") Var(\"%10.1\"))\n"
      "  Ret(Var(\"%10.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"@0.x\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%0.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%1.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%5.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%8.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UInt\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%9.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UInt\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%1.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%1.1.nb0\", \"%10.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%4.1.nb0\", \"%5.1\", \"%6.1\", \"%7.1\", \"%8.1\", \"%9.1\", \"@0.x\", \"@1.c.1\", \"@2.r.1\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestLowerings.test_shift_of_promoted_byte_is_logical (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"@0.p\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"@1.s\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%0.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%1.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%2.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%3.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UInt\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"@0.p\", \"@1.s\"]}}}",
      "Function(\"f\" true [\"@0.p\" \"@1.s\"] [\n"
      "  ZeroExtend(Var(\"@0.p\") Var(\"%0.1\"))\n"
      "  ZeroExtend(Var(\"@1.s\") Var(\"%1.1\"))\n"
      "  Binary(RightShift Var(\"%1.1\") Constant(ConstInt(5)) Var(\"%2.1\"))\n"
      "  Binary(BitwiseAnd Var(\"%2.1\") Constant(ConstInt(3)) Var(\"%3.1\"))\n"
      "  Binary(Add Var(\"%3.1\") Constant(ConstInt(1)) Var(\"%4.1\"))\n"
      "  Binary(Multiply Var(\"%0.1\") Var(\"%4.1\") Var(\"%6.1\"))\n"
      "  Ret(Var(\"%6.1\"))\n"
      "])\n",
      "Function(\"f\" true [\"@0.p\" \"@1.s\"] [\n"
      "  ZeroExtend(Var(\"@0.p\") Var(\"%0.1\"))\n"
      "  ZeroExtend(Var(\"@1.s\") Var(\"%1.1\"))\n"
      "  Binary(RightShift Var(\"@1.s\") Constant(ConstInt(5)) Var(\"%2.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%2.1.nb0\") Var(\"%2.1\"))\n"
      "  Binary(BitwiseAnd Var(\"%2.1\") Constant(ConstInt(3)) Var(\"%3.1\"))\n"
      "  Binary(Add Var(\"%3.1\") Constant(ConstInt(1)) Var(\"%4.1\"))\n"
      "  Truncate(Var(\"%4.1\") Var(\"%6.1.lo0\"))\n"
      "  ZeroExtend(Var(\"%6.1.lo0\") Var(\"%6.1.nw0\"))\n"
      "  Binary(Multiply Var(\"%0.1\") Var(\"%6.1.nw0\") Var(\"%6.1\"))\n"
      "  Ret(Var(\"%6.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"@0.p\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"@1.s\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%0.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%1.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%2.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%3.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UInt\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%2.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%0.1\", \"%1.1\", \"%2.1\", \"%2.1.nb0\", \"%3.1\", \"%4.1\", \"%5.1\", \"%6.1\", \"%6.1.lo0\", \"%6.1.nw0\", \"@0.p\", \"@1.s\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestLowerings.test_variable_shifts_are_loops (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"@4.x\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"@5.n\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%4.1\", \"%5.1\", \"%6.1\", \"%7.1\", \"@4.x\", \"@5.n\"]}}}",
      "Function(\"h\" true [\"@4.x\" \"@5.n\"] [\n"
      "  ZeroExtend(Var(\"@4.x\") Var(\"%4.1\"))\n"
      "  ZeroExtend(Var(\"@5.n\") Var(\"%5.1\"))\n"
      "  Binary(RightShift Var(\"%4.1\") Var(\"%5.1\") Var(\"%6.1\"))\n"
      "  Truncate(Var(\"%6.1\") Var(\"%7.1\"))\n"
      "  Ret(Var(\"%7.1\"))\n"
      "])\n",
      "Function(\"h\" true [\"@4.x\" \"@5.n\"] [\n"
      "  ZeroExtend(Var(\"@4.x\") Var(\"%4.1\"))\n"
      "  ZeroExtend(Var(\"@5.n\") Var(\"%5.1\"))\n"
      "  Binary(RightShift Var(\"@4.x\") Var(\"@5.n\") Var(\"%6.1.nb0\"))\n"
      "  ZeroExtend(Var(\"%6.1.nb0\") Var(\"%6.1\"))\n"
      "  Truncate(Var(\"%6.1\") Var(\"%7.1\"))\n"
      "  Ret(Var(\"%7.1\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"@4.x\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"@5.n\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%4.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"%6.1.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"%4.1\", \"%5.1\", \"%6.1\", \"%6.1.nb0\", \"%7.1\", \"@4.x\", \"@5.n\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_bounded_wide_value_is_truncated (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"t\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"w\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(BitwiseAnd Var(\"w\") Constant(ConstInt(63)) Var(\"t\"))\n"
      "  Binary(Divide Var(\"t\") Constant(ConstInt(5)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(BitwiseAnd Var(\"w\") Constant(ConstInt(63)) Var(\"t\"))\n"
      "  Truncate(Var(\"t\") Var(\"r.lo0\"))\n"
      "  Binary(Divide Var(\"r.lo0\") Constant(ConstUChar(5)) Var(\"r.nb0\"))\n"
      "  ZeroExtend(Var(\"r.nb0\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"t\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"w\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"r.lo0\", \"r.nb0\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_divide_by_constant_becomes_byte_divide (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"ze\") Constant(ConstInt(20)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"b\") Constant(ConstUChar(20)) Var(\"r.nb0\"))\n"
      "  ZeroExtend(Var(\"r.nb0\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"r.nb0\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_divisor_out_of_range_is_left (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"ze\") Constant(ConstInt(-3)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"ze\") Constant(ConstInt(-3)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_divisor_out_of_range_is_left (standalone) (2)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"ze\") Constant(ConstInt(0)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"ze\") Constant(ConstInt(0)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_divisor_out_of_range_is_left (standalone) (3)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"ze\") Constant(ConstInt(256)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"ze\") Constant(ConstInt(256)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_left_shift_past_a_byte_is_left (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(LeftShift Var(\"ze\") Constant(ConstInt(1)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(LeftShift Var(\"ze\") Constant(ConstInt(1)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_left_shift_that_stays_a_byte (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"t\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"t.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"t.nb0\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(RightShift Var(\"b\") Constant(ConstInt(3)) Var(\"t.nb0\"))\n"
      "  ZeroExtend(Var(\"t.nb0\") Var(\"t\"))\n"
      "  Binary(LeftShift Var(\"t\") Constant(ConstInt(3)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(RightShift Var(\"b\") Constant(ConstInt(3)) Var(\"t.nb0\"))\n"
      "  ZeroExtend(Var(\"t.nb0\") Var(\"t\"))\n"
      "  Binary(LeftShift Var(\"t.nb0\") Constant(ConstUChar(3)) Var(\"r.nb0\"))\n"
      "  ZeroExtend(Var(\"r.nb0\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"t\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"t.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"r.nb0\", \"s\", \"se\", \"t\", \"t.nb0\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_left_shift_that_stays_a_byte (standalone) (2)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"t\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(RightShift Var(\"ze\") Constant(ConstInt(3)) Var(\"t\"))\n"
      "  Binary(LeftShift Var(\"t\") Constant(ConstInt(3)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(RightShift Var(\"b\") Constant(ConstInt(3)) Var(\"t.nb0\"))\n"
      "  ZeroExtend(Var(\"t.nb0\") Var(\"t\"))\n"
      "  Binary(LeftShift Var(\"t\") Constant(ConstInt(3)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"t\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"t.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"t.nb0\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_modulo_by_byte_var (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"c\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"zc\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Modulo Var(\"ze\") Var(\"zc\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Modulo Var(\"b\") Var(\"c\") Var(\"r.nb0\"))\n"
      "  ZeroExtend(Var(\"r.nb0\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"c\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"zc\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"r.nb0\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_multiply_of_extended_bytes_is_left (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"c\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"zc\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Multiply Var(\"ze\") Var(\"zc\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Multiply Var(\"ze\") Var(\"zc\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_multiply_reads_bounded_operand_as_extended_byte (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"c\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"zc\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"t\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"u\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Add Var(\"zc\") Constant(ConstInt(1)) Var(\"t\"))\n"
      "  Binary(BitwiseAnd Var(\"t\") Constant(ConstInt(7)) Var(\"u\"))\n"
      "  Binary(Multiply Var(\"ze\") Var(\"u\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Add Var(\"zc\") Constant(ConstInt(1)) Var(\"t\"))\n"
      "  Binary(BitwiseAnd Var(\"t\") Constant(ConstInt(7)) Var(\"u\"))\n"
      "  Truncate(Var(\"u\") Var(\"r.lo0\"))\n"
      "  ZeroExtend(Var(\"r.lo0\") Var(\"r.nw0\"))\n"
      "  Binary(Multiply Var(\"ze\") Var(\"r.nw0\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"c\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"zc\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"t\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"u\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r.lo0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r.nw0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"r.lo0\", \"r.nw0\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_right_shift_by_eight_is_zero (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(RightShift Var(\"ze\") Constant(ConstInt(9)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Copy(Constant(ConstInt(0)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_right_shift_of_byte_by_variable (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"c\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(RightShift Var(\"ze\") Var(\"zc\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(RightShift Var(\"b\") Var(\"c\") Var(\"r.nb0\"))\n"
      "  ZeroExtend(Var(\"r.nb0\") Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "{\"args\": {}, \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"b\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"c\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"ze\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r.nb0\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"UChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"r.nb0\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}");
}

TEST_CASE("tac_narrow_byte_range: test_narrow_byte_range.TestNarrowByteRange.test_signed_dividend_is_left (standalone) (1)") {
  check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", \"fields\": {\"_table\": {\"dict\": [[\"s\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"SChar\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"se\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}], [\"r\", {\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": \"c99_ast\", \"dump\": \"Int\\n\"}, \"attrs\": {\"object\": \"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": false}}}}]]}}}, \"ssa_dsts\": {\"set\": [\"b\", \"c\", \"r\", \"s\", \"se\", \"t\", \"u\", \"uw\", \"w\", \"zc\", \"ze\"]}}}",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"se\") Constant(ConstInt(3)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n"
      "  Binary(Divide Var(\"se\") Constant(ConstInt(3)) Var(\"r\"))\n"
      "  Ret(Var(\"r\"))\n"
      "])\n",
      "");
}
