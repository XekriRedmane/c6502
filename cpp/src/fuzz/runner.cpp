#include "fuzz/runner.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "compile_command.h"
#include "diagnostics.h"
#include "errors.h"
#include "passes/ir_check.h"
#include "sim/assembler.h"
#include "sim/cpu.h"
#include "sim/runtime.h"
#include "sim/source_sim.h"
#include "tac_sim_modes.h"

namespace c6502::fuzz {

namespace {

constexpr std::size_t kMessageChars = 120;

constexpr const char* kBackendLimits[] = {"local_bytes", "frame offset"};

std::string first_chars(const std::string& s, std::size_t n) {
  std::size_t i = 0;
  for (std::size_t chars = 0; i < s.size() && chars < n; ++chars) {
    const auto c = static_cast<unsigned char>(s[i]);
    i += c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
  }
  return s.substr(0, std::min(i, s.size()));
}

std::string unqualified_class_name(const std::string& python_type) {
  const std::size_t dot = python_type.rfind('.');
  return dot == std::string::npos ? python_type : python_type.substr(dot + 1);
}

Result error_result(const std::string& python_type, const std::string& message) {
  return "ERR " + unqualified_class_name(python_type) + ": " + first_chars(message, kMessageChars);
}

passes::FrontEndOptions front_options(const std::string& include_dir) {
  passes::FrontEndOptions o;
  o.include_dir = include_dir;
  return o;
}

}  // namespace

const char* mode_name(Mode m) {
  switch (m) {
    case Mode::kTac: return "tac";
    case Mode::kUnopt: return "unopt";
    case Mode::kOpt: return "opt";
  }
  return "";
}

std::int64_t s16(std::int64_t v) {
  v &= 0xFFFF;
  return v & 0x8000 ? v - 0x10000 : v;
}

Runner::Runner(std::string include_dir) : include_dir_(std::move(include_dir)) {}

Result Runner::run_tac(const std::string& src) const {
  const passes::ir_check::Enabled checks(true);
  std::string err;
  std::vector<diagnostics::CompileWarning> warnings;
  tac_sim::Outcome o;
  try {
    tac_sim_modes::Translated t;
    {
      diagnostics::Collecting block(warnings);
      t = tac_sim_modes::translate(src, front_options(include_dir_), err);
    }
    std::cerr << err;
    err.clear();
    o = tac_sim::run_main(t.tac, t.symbols, &t.types, kMaxTacSteps);
  } catch (const CompileError& e) {
    std::cerr << err;
    return error_result(e.python_type(), e.what());
  } catch (const InternalError& e) {
    std::cerr << err;
    return error_result("InternalError", e.what());
  } catch (const std::exception& e) {
    std::cerr << err;
    return error_result("std::exception", e.what());
  }
  if (o.error_type == "TimeoutError") return std::string("TIMEOUT");
  if (o.error_type) return error_result(*o.error_type, o.error_message);
  if (!o.value) return std::string("ERR non-int result None");
  return s16(static_cast<std::int64_t>(*o.value & 0xFFFF));
}

std::vector<std::string> units_of(const std::string& src) {
  std::vector<std::size_t> starts;
  for (std::size_t at = 0; at < src.size();) {
    const std::size_t nl = src.find('\n', at);
    const std::size_t end = nl == std::string::npos ? src.size() : nl;
    std::string_view line(src.data() + at, end - at);
    if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
    if (line == kUnitMarker) starts.push_back(at);
    at = end + 1;
  }
  if (starts.size() < 2) return {src};
  std::vector<std::string> out;
  for (std::size_t k = 0; k < starts.size(); ++k) {
    const std::size_t end = k + 1 < starts.size() ? starts[k + 1] : src.size();
    out.push_back(src.substr(starts[k], end - starts[k]));
  }
  return out;
}

Result Runner::run_linked(const std::vector<std::string>& units, bool optimize,
                          const std::function<void()>& compiled) const {
  namespace fs = std::filesystem;
  static std::atomic<unsigned> counter{0};
  const fs::path dir =
      fs::temp_directory_path() /
      ("c6502-units-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) +
       "-" + std::to_string(counter++));
  fs::create_directories(dir);
  struct Remove {
    fs::path dir;
    ~Remove() {
      std::error_code ec;
      fs::remove_all(dir, ec);
    }
  } remove{dir};
  compile_command::Options options;
  options.include_dir = include_dir_;
  options.check_ir = true;
  // Returns the outcome's error as a result of the class `type`, or none
  // when it succeeded. The message starts after the `PATH: error: ` that
  // the command puts first, so that the part a result keeps holds the
  // error itself, such as the `local_bytes` of a frame over the limit.
  const auto failed = [](const compile_command::Outcome& o,
                         const std::string& type) -> std::optional<Result> {
    if (o.raised) return error_result(o.raised->type, o.raised->message);
    if (o.status == 0) return std::nullopt;
    std::string message = o.err();
    constexpr std::string_view kError = "error: ";
    if (const std::size_t at = message.find(kError); at != std::string::npos) {
      message.erase(0, at + kError.size());
    }
    return error_result(type, message);
  };
  std::vector<std::string> link_argv{"c6502"};
  for (std::size_t k = 0; k < units.size(); ++k) {
    const std::string c = compile_command::path_text(dir / ("u" + std::to_string(k) + ".c"));
    const std::string o = compile_command::path_text(dir / ("u" + std::to_string(k) + ".o"));
    if (compile_command::write_bytes(c, units[k]) != 0) return std::string("ERR can't write " + c);
    std::vector<std::string> argv{"c6502", "-c"};
    if (optimize) argv.push_back("-O");
    argv.insert(argv.end(), {c, "-o", o});
    if (const auto e = failed(compile_command::run(argv, options), "CompileError")) return *e;
    link_argv.push_back(o);
  }
  const std::string exe = compile_command::path_text(dir / "a.out");
  link_argv.insert(link_argv.end(), {"-o", exe});
  for (std::string& d : sim::defsym_args()) link_argv.push_back(std::move(d));
  if (const auto e = failed(compile_command::run(link_argv, options), "LinkError")) return *e;
  if (compiled) compiled();
  sim::SimResult result;
  try {
    std::ifstream in(compile_command::utf8_path(exe), std::ios::binary);
    const std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    sim::Simulation s = sim::build_linked_sim(bytes);
    result = s.run(kMaxCycles, sim::AtLimit::kReturn);
  } catch (const sim::HookError& e) {
    return error_result(e.python_type(), e.what());
  } catch (const sim::CpuError& e) {
    return error_result("CpuError", e.what());
  } catch (const std::exception& e) {
    return error_result("std::exception", e.what());
  }
  if (result.timed_out) return std::string("TIMEOUT");
  return result.return_int_signed();
}

Result Runner::run_asm(const std::string& src, bool optimize,
                       const std::function<void()>& compiled) const {
  if (const std::vector<std::string> units = units_of(src); units.size() > 1) {
    return run_linked(units, optimize, compiled);
  }
  sim::SourceOptions options;
  options.include_dir = include_dir_;
  options.optimize = optimize;
  options.check_ir = true;
  std::string err;
  sim::SimResult result;
  try {
    sim::Simulation s = sim::build_source_sim(src, options, err);
    std::cerr << err;
    err.clear();
    if (compiled) compiled();
    result = s.run(kMaxCycles, sim::AtLimit::kReturn);
  } catch (const CompileError& e) {
    std::cerr << err;
    return error_result(e.python_type(), e.what());
  } catch (const InternalError& e) {
    std::cerr << err;
    return error_result("InternalError", e.what());
  } catch (const sim::AssemblerError& e) {
    return error_result("AssemblerError", e.what());
  } catch (const sim::HookError& e) {
    return error_result(e.python_type(), e.what());
  } catch (const sim::CpuError& e) {
    return error_result("CpuError", e.what());
  } catch (const std::invalid_argument& e) {
    return error_result("ValueError", e.what());
  } catch (const std::exception& e) {
    std::cerr << err;
    return error_result("std::exception", e.what());
  }
  if (result.timed_out) return std::string("TIMEOUT");
  return result.return_int_signed();
}

Results Runner::run_all(const std::string& src,
                        const std::function<void(const Results&)>& progress) const {
  Results r;
  r[Mode::kTac] = run_tac(src);
  r[Mode::kOpt] = run_asm(src, true);
  if (!progress) {
    r[Mode::kUnopt] = run_asm(src, false);
    return r;
  }
  r[Mode::kUnopt] = std::string(kCompileTimeout);
  progress(r);
  r[Mode::kUnopt] = run_asm(src, false, [&] {
    r[Mode::kUnopt] = std::string("TIMEOUT");
    progress(r);
  });
  return r;
}

bool is_error(const Result& r) { return std::holds_alternative<std::string>(r); }

bool is_backend_limit(const Result& r) {
  const std::string* text = std::get_if<std::string>(&r);
  if (text == nullptr) return false;
  for (const char* limit : kBackendLimits) {
    if (text->find(limit) != std::string::npos) return true;
  }
  return false;
}

std::vector<Mode> disagreements(const Results& res, std::optional<std::int64_t> expected) {
  std::vector<Mode> out;
  if (expected) {
    for (Mode m : kModes) {
      if (res[m] != Result(*expected)) out.push_back(m);
    }
    return out;
  }
  const Result& ref = res[Mode::kTac];
  if (is_error(ref)) return {std::begin(kModes), std::end(kModes)};
  for (Mode m : {Mode::kUnopt, Mode::kOpt}) {
    if (res[m] != ref) out.push_back(m);
  }
  return out;
}

bool over_limit(const Results& res, const std::vector<Mode>& bad) {
  const Result timeout = std::string("TIMEOUT");
  return !bad.empty() && res[Mode::kOpt] == res[Mode::kTac] &&
         std::all_of(bad.begin(), bad.end(), [&](Mode m) {
           return res[m] == timeout || (m == Mode::kUnopt && is_backend_limit(res[m]));
         });
}

std::string limits_reached(const Results& res, const std::vector<Mode>& bad, bool stopped) {
  std::string out;
  for (Mode m : bad) {
    std::string limit;
    if (res[m] == Result(std::string("TIMEOUT"))) {
      limit = m == Mode::kTac ? "step" : m == Mode::kUnopt && stopped ? "time" : "cycle";
    } else if (is_backend_limit(res[m])) {
      limit = "frame";
    } else {
      continue;
    }
    out += std::string(out.empty() ? "" : " and ") + mode_name(m) + " past the " + limit + " limit";
  }
  return out;
}

void Tally::add_over_limit(const std::string& limits_text) {
  ++over_limit;
  ++limits[limits_text];
}

std::string Tally::text(std::int64_t count) const {
  std::string kinds;
  for (const auto& [what, n] : limits) {
    kinds += (kinds.empty() ? " (" : ", ") + std::to_string(n) + " with " + what;
  }
  if (!kinds.empty()) kinds += ")";
  return std::to_string(wrong) + " wrong, " + std::to_string(over_limit) + " over the limit" +
         kinds + ", " + std::to_string(rejected) + " rejected, of " + std::to_string(count) +
         " programs";
}

std::string format_result(const Results& res) {
  std::string out;
  for (Mode m : kModes) {
    if (!out.empty()) out += ' ';
    out += std::string(mode_name(m)) + "=";
    const Result& r = res[m];
    out += is_error(r) ? std::get<std::string>(r) : std::to_string(std::get<std::int64_t>(r));
  }
  return out;
}

std::optional<std::int64_t> expected_of(const std::string& src) {
  auto space = [](char c) { return c == ' ' || (c >= '\t' && c <= '\r'); };
  for (std::size_t at = src.find("//"); at != std::string::npos; at = src.find("//", at + 1)) {
    std::size_t i = at + 2;
    while (i < src.size() && space(src[i])) ++i;
    if (src.compare(i, 7, "expect:") != 0) continue;
    i += 7;
    while (i < src.size() && space(src[i])) ++i;
    const bool negative = i < src.size() && src[i] == '-';
    if (negative) ++i;
    if (i >= src.size() || !std::isdigit(static_cast<unsigned char>(src[i]))) continue;
    std::int64_t v = 0;
    for (; i < src.size() && std::isdigit(static_cast<unsigned char>(src[i])); ++i) {
      v = (v * 10 + (src[i] - '0')) & 0xFFFF;
    }
    return s16(negative ? -v : v);
  }
  return std::nullopt;
}

}  // namespace c6502::fuzz
