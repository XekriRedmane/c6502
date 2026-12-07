// The checks `c6502cpp check-captures` makes of a recorded stage call
// (src/passes/stage_registry.h).
#pragma once

#include <cstddef>
#include <string>

#include "capture.h"
#include "passes/stage_registry.h"

namespace c6502::stage_checks {

struct Result {
  // Why a value of the call didn't make the trip from its tagged JSON
  // (or dump) to the compiler's form and back to the same text, or
  // empty when every one did: the input, each argument, each argument
  // the call changed, and the result.
  std::string tables_error;
  // Whether the call runs, and then whether its result and the
  // arguments it changed match the record, and if not the first line of
  // the output where they differ.
  bool ported = false;
  bool matched = false;
  std::string mismatch;
  // The output of a call that ran and didn't match, which
  // `check-captures --got <dir>` writes out for comparing with the
  // record.
  std::string got;
  // The `mutated` JSON of a call whose result matched the record and
  // whose changed arguments didn't. `check-captures --got <dir>` writes
  // it to `<dir>/<record's file name>.mutated`.
  std::string got_mutated;
};

// Returns the JSON object `{"type": ..., "message": ...}` that a record
// holds for an exception of the class `type` with the message
// `message`.
std::string error_text(std::string_view type, std::string_view message);

// Checks `call` against the signature `sig`, and runs it when the
// signature has a runner.
Result check(const capture::Call& call, const passes::StageSignature& sig);

}  // namespace c6502::stage_checks
