// The exceptions of the compiler.
#pragma once

#include <stdexcept>
#include <string>
#include <utility>

namespace c6502 {

// A problem with the program being compiled. The CLI prints the message
// as a one-line error. `python_type` names the error's class
// (`ParserError`, `TypeCheckError`, `ValueError`, ...), which the
// golden files and the recorded cases hold, so that a test can check
// that a program is rejected for the right reason.
class CompileError : public std::runtime_error {
 public:
  CompileError(std::string python_type, const std::string& message)
      : std::runtime_error(message), python_type_(std::move(python_type)) {}

  const std::string& python_type() const noexcept { return python_type_; }

 private:
  std::string python_type_;
};

// A bug in the compiler. The CLI prints it with "internal error" in
// front and exits with status 3.
class InternalError : public std::logic_error {
 public:
  using std::logic_error::logic_error;
};

}  // namespace c6502
