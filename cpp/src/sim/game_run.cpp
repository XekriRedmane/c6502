#include "sim/game_run.h"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <map>
#include <optional>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string_view>

#include "binutils/elf.h"
#include "binutils/opcodes.h"
#include "sim/cpu_run.h"
#include "sim/games.h"

namespace c6502::sim::game_run {

namespace {

using games::Bytes;

struct Options {
  std::string game;
  std::string script;
  std::optional<std::string> exe;
  std::optional<std::size_t> events;
  std::string ld = "examples/ali_baba/ali_baba.ld";
  std::optional<std::size_t> steps_after;
  std::size_t steps = 0;
  std::optional<std::string> output;
  std::optional<std::string> keys;
  std::optional<std::string> memory;
  std::optional<std::string> profile;
};

struct UsageError : std::runtime_error {
  using std::runtime_error::runtime_error;
};

std::size_t number(const std::string& text, const std::string& option) {
  std::size_t used = 0;
  unsigned long long n = 0;
  try {
    n = std::stoull(text, &used);
  } catch (const std::exception&) {
    used = 0;
  }
  if (used != text.size() || text.empty()) throw UsageError(option + " takes a number, not " + text);
  return static_cast<std::size_t>(n);
}

Options parse(const std::vector<std::string>& args) {
  Options o;
  std::vector<std::string> positional;
  for (std::size_t i = 0; i < args.size(); ++i) {
    const std::string& a = args[i];
    const auto value = [&]() -> const std::string& {
      if (i + 1 >= args.size()) throw UsageError(a + " needs a value");
      return args[++i];
    };
    if (a == "--exe") {
      o.exe = value();
    } else if (a == "--events") {
      o.events = number(value(), a);
    } else if (a == "--ld") {
      o.ld = value();
    } else if (a == "--steps-after") {
      o.steps_after = number(value(), a);
    } else if (a == "--steps") {
      o.steps = number(value(), a);
    } else if (a == "-o") {
      o.output = value();
    } else if (a == "--keys") {
      o.keys = value();
    } else if (a == "--memory") {
      o.memory = value();
    } else if (a == "--profile") {
      o.profile = value();
    } else if (!a.empty() && a[0] == '-') {
      throw UsageError("unknown option " + a);
    } else {
      positional.push_back(a);
    }
  }
  if (positional.size() != 2) throw UsageError("game-run takes a game and a script");
  o.game = positional[0];
  o.script = positional[1];
  if ((o.keys || o.memory || o.profile) && o.game != "ultima1") {
    throw UsageError("--keys, --memory, and --profile are for ultima1 only");
  }
  return o;
}

std::string required_env(const char* name) {
  const std::optional<std::string> value = games::env(name);
  if (!value) throw std::runtime_error(std::string("set ") + name);
  return *value;
}

std::uint32_t crc(const Bytes& bytes) {
  return cpu_run::crc32(std::string_view(reinterpret_cast<const char*>(bytes.data()), bytes.size()));
}

std::uint32_t state(const Cpu& cpu) { return cpu_run::digest(cpu, {}); }

std::string hex_bytes(const Bytes& bytes) {
  std::string out;
  char buf[4];
  for (const std::uint8_t b : bytes) {
    std::snprintf(buf, sizeof buf, "%02X", b);
    out += buf;
  }
  return out;
}

// The digests of the events and the steps a run records, which every
// machine gives through its `on_event` and `after_step`.
struct Recorder {
  std::map<std::size_t, std::uint32_t> digests;
  std::optional<std::size_t> steps_after;
  std::size_t steps = 0;
  std::vector<std::string> step_lines;

  void event(std::size_t index, const Cpu& cpu) { digests[index] = state(cpu); }
  // The undefined opcodes executed, which py65 runs as a skip of one
  // byte, by opcode.
  std::map<int, std::uint64_t> undefined;

  void step(std::size_t events_so_far, const Cpu& cpu, std::uint8_t op) {
    if (binutils::opcodes::decode(op) == nullptr) ++undefined[op];
    if (!steps_after || events_so_far <= *steps_after || step_lines.size() >= steps) return;
    std::ostringstream line;
    line << "step " << cpu.pc << ' ' << int{cpu.a} << ' ' << int{cpu.x} << ' ' << int{cpu.y} << ' ' << int{cpu.sp}
         << ' ' << int{cpu.p} << ' ' << cpu.cycles;
    step_lines.push_back(line.str());
  }
  std::string digest(std::size_t index) const {
    const auto it = digests.find(index);
    return it == digests.end() ? "-" : std::to_string(it->second);
  }
  void write_steps(std::ostream& out) const {
    for (const std::string& line : step_lines) out << line << '\n';
    out << "undefined";
    for (const auto& [op, n] : undefined) out << ' ' << op << ':' << n;
    out << '\n';
  }
};

binutils::elf::ElfFile read_exe(const std::string& path) {
  const Bytes bytes = games::read_bytes(path);
  return binutils::elf::read(std::string_view(reinterpret_cast<const char*>(bytes.data()), bytes.size()), path);
}

void run_zork(const Options& o, std::ostream& out) {
  const Bytes dsk = games::read_bytes(required_env("ZORK_DSK"));
  const games::ZorkSession& session = games::zork_session(o.script);
  std::unique_ptr<games::ZorkRun> run;
  if (o.exe) {
    const Bytes exe = games::read_bytes(*o.exe);
    run = games::zork_program(std::string_view(reinterpret_cast<const char*>(exe.data()), exe.size()), dsk, session);
  } else {
    run = games::zork_original(dsk, session);
  }
  Recorder rec{{}, o.steps_after, o.steps, {}};
  apple2::Apple2& a = run->machine;
  a.on_call = [&](const Cpu& cpu) { rec.event(a.calls.size() - 1, cpu); };
  a.after_step = [&](const Cpu& cpu, std::uint8_t op) { rec.step(a.calls.size(), cpu, op); };
  const apple2::Stop stop = run->run();
  for (std::size_t i = 0; i < a.calls.size(); ++i) {
    out << "call " << i << ' ';
    if (const auto* m = std::get_if<apple2::MonitorCall>(&a.calls[i])) {
      out << apple2::routine_name(m->routine) << ' ' << (m->a ? std::to_string(*m->a) : "-") << ' ' << int{m->ch}
          << ' ' << int{m->cv} << ' ' << int{m->invflg};
    } else {
      const auto& r = std::get<apple2::RwtsCall>(a.calls[i]);
      out << "RWTS " << int{r.slot} << ' ' << int{r.drive} << ' ' << int{r.track} << ' ' << int{r.sector} << ' '
          << int{r.command};
    }
    out << " state " << rec.digest(i) << '\n';
  }
  for (const apple2::SectorWrite& w : a.written) {
    out << "write " << int{w.slot} << ' ' << int{w.drive} << ' ' << int{w.track} << ' ' << int{w.sector} << '\n';
  }
  out << "printer " << a.printer.size() << ' ' << crc(a.printer) << '\n';
  const std::string text = a.text();
  out << "text " << cpu_run::crc32(text) << '\n';
  for (const auto& [key, disk] : a.disks) {
    out << "disk " << int{key.first} << ' ' << int{key.second} << ' ' << crc(disk) << '\n';
  }
  rec.write_steps(out);
  out << "end state " << state(run->cpu) << " memory " << crc(run->cpu.memory) << " instructions "
      << a.instructions << " why " << apple2::stop_name(stop) << '\n';
}

std::string lode_runner_end(lode_runner::End end) {
  switch (end) {
    case lode_runner::End::kCycles: return "cycles";
    case lode_runner::End::kStop: return "stop";
    case lode_runner::End::kBrk: return "brk";
    case lode_runner::End::kReturned: return "returned";
  }
  return "?";
}

void run_lode_runner(const Options& o, std::ostream& out) {
  const games::LodeRunnerFiles files = games::LodeRunnerFiles::read(required_env("LODE_RUNNER_DIR"));
  const games::LodeRunnerScript& script = games::lode_runner_script(o.script);
  const Bytes disk = games::lode_runner_disk(files.disk, script.disk);
  const auto original = [&]() { return lode_runner::original_machine(files.image, disk, script.keys); };
  std::optional<lode_runner::Machine> machine;
  std::function<bool(const lode_runner::Machine&)> stop;
  std::uint64_t max_cycles = script.max_cycles;
  if (o.exe) {
    std::size_t n = 0;
    if (o.events) {
      n = *o.events;
    } else {
      lode_runner::Machine first = original();
      first.run(script.max_cycles, games::mode_change(script.mode_before, script.mode_after));
      n = first.events.size();
    }
    machine.emplace(lode_runner::program_machine(files.image, read_exe(*o.exe), disk, script.keys));
    max_cycles = machine->cpu.cycles + 2 * script.max_cycles;
    stop = [n](const lode_runner::Machine& m) { return m.events.size() >= n; };
  } else {
    machine.emplace(original());
    stop = games::mode_change(script.mode_before, script.mode_after);
  }
  Recorder rec{{}, o.steps_after, o.steps, {}};
  lode_runner::Machine& m = *machine;
  m.on_event = [&](const Cpu& cpu) { rec.event(m.events.size() - 1, cpu); };
  m.after_step = [&](const Cpu& cpu, std::uint8_t op) { rec.step(m.events.size(), cpu, op); };
  const lode_runner::End end = m.run(max_cycles, stop);
  for (std::size_t i = 0; i < m.events.size(); ++i) {
    const lode_runner::Event& e = m.events.events[i];
    out << "event " << i << ' ' << e.code << ' ' << e.page1 << ' ' << e.page2 << ' ' << e.pc << ' ' << e.cycles
        << " state " << rec.digest(i);
    if (const auto r = m.events.rwts.find(i); r != m.events.rwts.end()) {
      out << " rwts " << int{r->second.command} << ' ' << int{r->second.track} << ' ' << int{r->second.sector} << ' '
          << crc(r->second.buffer);
    }
    out << '\n';
  }
  rec.write_steps(out);
  out << "end state " << state(m.cpu) << " memory " << crc(m.cpu.memory) << " disk " << crc(m.disk) << " kbd "
      << m.kbd_reads << ' ' << int{m.kbd_latch} << " display " << m.text << ' ' << m.mixed << ' ' << m.page2 << ' '
      << m.hires << " instructions " << m.instructions << " why " << lode_runner_end(end) << '\n';
}

// Writes each script's coverage of the original, and the routines of
// the C program's spans that no script reaches.
void ali_baba_coverage(games::AliBabaFiles& files, std::ostream& out) {
  const std::vector<ali_baba::Span> spans(ali_baba::kCodeSpans.begin(), ali_baba::kCodeSpans.end());
  std::vector<std::uint8_t> seen(0x10000);
  for (const games::AliBabaScript& script : games::ali_baba_scripts()) {
    const std::unique_ptr<ali_baba::Machine> machine = files.run_original(script);
    const ali_baba::Coverage cov = ali_baba::coverage(machine->seen, files.labels, &spans);
    out << script.name << ": " << machine->events.size() << " events, " << cov.summary()
        << " in the C program's spans\n";
    for (std::size_t i = 0; i < seen.size(); ++i) seen[i] |= machine->seen[i];
  }
  const ali_baba::Coverage cov = ali_baba::coverage(seen, files.labels, &spans);
  out << "all: " << cov.summary() << "; not reached:\n  ";
  const std::vector<std::string> missed = cov.missed();
  for (std::size_t i = 0; i < missed.size(); ++i) out << (i == 0 ? "" : " ") << missed[i];
  out << '\n';
}

void run_ali_baba(const Options& o, std::ostream& out) {
  games::AliBabaFiles files(required_env("ALI_BABA_DIR"));
  if (o.script == "coverage" && !o.exe) {
    ali_baba_coverage(files, out);
    return;
  }
  const games::AliBabaScript& script = games::ali_baba_script(o.script);
  std::unique_ptr<ali_baba::Machine> machine;
  std::function<bool(const ali_baba::Machine&)> stop;
  std::uint64_t max_cycles = script.max_cycles;
  if (o.exe) {
    std::size_t n = o.events ? *o.events : files.run_original(script)->events.size();
    machine = games::ali_baba_program(files, read_exe(*o.exe), games::read_text(o.ld), script);
    max_cycles = machine->cpu.cycles + 2 * script.max_cycles;
    stop = [n](const ali_baba::Machine& m) { return m.events.size() >= n; };
  } else {
    machine = files.original(script);
    const int end = script.end;
    stop = [end](const ali_baba::Machine& m) { return m.kbd_reads >= end; };
  }
  Recorder rec{{}, o.steps_after, o.steps, {}};
  ali_baba::Machine& m = *machine;
  m.on_event = [&](const Cpu& cpu) { rec.event(m.events.size() - 1, cpu); };
  m.after_step = [&](const Cpu& cpu, std::uint8_t op) { rec.step(m.events.size(), cpu, op); };
  const ali_baba::End end = m.run(max_cycles, stop);
  for (std::size_t i = 0; i < m.events.size(); ++i) {
    const ali_baba::Event& e = m.events.events[i];
    out << "event " << i << ' ' << e.code << ' ' << e.page1 << ' ' << e.arg << ' ' << e.pc << ' ' << e.cycles
        << " state " << rec.digest(i);
    if (const auto d = m.events.disk.find(i); d != m.events.disk.end()) {
      const ali_baba::DiskRecord& r = d->second;
      out << " disk " << r.entry << ' ' << int{r.carry} << ' ' << r.half_track << ' '
          << (r.iob.empty() ? "-" : hex_bytes(r.iob)) << ' ' << (r.buffer.empty() ? "-" : std::to_string(crc(r.buffer)));
    }
    out << '\n';
  }
  rec.write_steps(out);
  const disk2::DiskII& c = m.disk;
  out << "controller " << c.selected << ' ' << c.motor << ' ' << c.motor_off_at << ' ' << c.q6 << ' ' << c.q7 << ' '
      << int{c.latch} << ' ' << c.position << '\n';
  for (const auto& [name, drive] : m.media) {
    Bytes tracks;
    for (const Bytes& t : drive.tracks) tracks.insert(tracks.end(), t.begin(), t.end());
    out << "medium " << name << " dsk " << crc(drive.to_dsk()) << " tracks " << crc(tracks) << " head "
        << drive.half_track << ' ' << drive.phases << '\n';
  }
  out << "end state " << state(m.cpu) << " memory " << crc(m.cpu.memory) << " seen " << crc(m.seen) << " kbd "
      << m.kbd_reads << ' ' << int{m.kbd_latch} << " display " << m.text << ' ' << m.mixed << ' ' << m.page2 << ' '
      << m.hires << ' ' << m.display_set << " instructions " << m.instructions << " why " << ali_baba::end_name(end)
      << '\n';
}

// Returns where the C program's bytes at `address` come from, for the
// profile: the output section of `exe` that holds them among those of
// the program file `owner`, .rest when `owner` is the runtime's helpers,
// or `owner` when the address is in none.
std::string section_of(const binutils::elf::ElfFile& exe, const std::string& owner, std::uint16_t address) {
  for (const games::Ultima1File& f : games::ultima1_files()) {
    if (f.name != owner) continue;
    std::vector<std::string> names = f.sections;
    names.push_back(f.over);
    for (const binutils::elf::SectionPtr& s : exe.sections) {
      if (std::find(names.begin(), names.end(), s->name) == names.end()) continue;
      if (address >= s->addr && address < s->addr + s->size()) return s->name;
    }
  }
  if (owner == ultima1::Machine::kHelpers) return ".rest";
  return owner;
}

// Writes the profile of `m`, a line "WHERE ADDRESS CYCLES" for each
// address an instruction ran at, and a line "WHERE ADDRESS CYCLES
// HWHERE HADDRESS" for each address HADDRESS of a helper that ran for
// the call at ADDRESS (`helper_profile`). WHERE and HWHERE are the
// addresses' owners, or with `exe` the C program's output sections.
void write_profile(const ultima1::Machine& m, const binutils::elf::ElfFile* exe, const std::string& path) {
  std::ofstream file(path, std::ios::binary);
  const auto where = [&](std::size_t owner, std::uint16_t address) {
    const std::string& name = m.owners[owner];
    return exe != nullptr ? section_of(*exe, name, address) : name;
  };
  for (const auto& [owner, cycles] : m.profile) {
    for (std::size_t a = 0; a < cycles.size(); ++a) {
      if (cycles[a] == 0) continue;
      file << where(owner, static_cast<std::uint16_t>(a)) << ' ' << a << ' ' << cycles[a] << '\n';
    }
  }
  const auto helpers = std::find(m.owners.begin(), m.owners.end(), ultima1::Machine::kHelpers);
  const auto helper_owner = static_cast<std::size_t>(helpers - m.owners.begin());
  for (const auto& [charge, cycles] : m.helper_profile) {
    file << where(charge.site_owner, charge.site) << ' ' << charge.site << ' ' << cycles << ' '
         << where(helper_owner, charge.helper) << ' ' << charge.helper << '\n';
  }
  if (!file) throw std::runtime_error("can't write " + path);
}

void run_ultima1(const Options& o, std::ostream& out) {
  const games::Ultima1Script& script = games::ultima1_script(o.script);
  std::vector<ultima1::KeyPress> keys = o.keys ? games::ultima1_keys(*o.keys) : script.keys;
  const std::size_t n_keys = keys.size();
  const prodos::Volume volume = games::ultima1_volume(required_env("ULTIMA1_DIR"));
  std::optional<binutils::elf::ElfFile> exe;
  if (o.exe) exe = read_exe(*o.exe);
  const std::unique_ptr<ultima1::Machine> machine =
      exe ? games::ultima1_program(games::ultima1_port(volume, *exe), games::ultima1_player_disk(volume, script),
                                   std::move(keys))
          : games::ultima1_original(volume, games::ultima1_player_disk(volume, script), std::move(keys));
  Recorder rec{{}, o.steps_after, o.steps, {}};
  ultima1::Machine& m = *machine;
  m.profiling = o.profile.has_value();
  m.on_event = [&](const Cpu& cpu) { rec.event(m.events.size() - 1, cpu); };
  m.after_step = [&](const Cpu& cpu, std::uint8_t op) { rec.step(m.events.size(), cpu, op); };
  const ultima1::End end = m.run(script.max_cycles, games::ultima1_end(n_keys, script.end));
  for (std::size_t i = 0; i < m.events.size(); ++i) {
    const ultima1::Event& e = m.events.events[i];
    out << "event " << i << ' ' << e.code << ' ' << e.pages << ' ' << e.arg << ' ' << e.pc << ' ' << e.cycles
        << " state " << rec.digest(i);
    if (const auto r = m.events.mli.find(i); r != m.events.mli.end()) {
      const prodos::Call& c = r->second.call;
      out << " mli " << int{c.number} << ' ' << (c.path.empty() ? "-" : c.path) << ' ' << int{c.error} << ' '
          << c.buffer << ' ' << c.request << ' ' << c.moved << ' ' << r->second.data;
    }
    out << '\n';
  }
  rec.write_steps(out);
  for (const prodos::Volume& v : m.mli.volumes) {
    for (const prodos::File& f : v.files) {
      out << "file /" << v.name << '/' << f.name << ' ' << int{f.type} << ' ' << f.aux << ' ' << int{f.access} << ' '
          << f.data.size() << ' ' << crc(f.data) << '\n';
    }
  }
  if (o.profile) write_profile(m, exe ? &*exe : nullptr, *o.profile);
  if (o.memory) {
    std::ofstream dump(*o.memory, std::ios::binary);
    dump.write(reinterpret_cast<const char*>(m.cpu.memory.data()), static_cast<std::streamsize>(m.cpu.memory.size()));
    if (!dump) throw std::runtime_error("can't write " + *o.memory);
  }
  out << "end state " << state(m.cpu) << " memory " << crc(m.cpu.memory) << " kbd " << m.kbd_reads << ' '
      << m.keys_taken << ' ' << int{m.kbd_latch} << " display " << m.text << ' ' << m.mixed << ' ' << m.page2 << ' '
      << m.hires << ' ' << m.display_set << " instructions " << m.instructions << " cycles " << m.cpu.cycles
      << " why " << ultima1::end_name(end) << '\n';
}

}  // namespace

int main(const std::vector<std::string>& args, std::ostream& out, std::ostream& err) {
  Options o;
  try {
    o = parse(args);
  } catch (const UsageError& e) {
    err << "game-run: " << e.what() << '\n';
    return 2;
  }
  std::ofstream file;
  if (o.output) {
    file.open(*o.output, std::ios::binary);
    if (!file) {
      err << "game-run: can't write " << *o.output << '\n';
      return 1;
    }
  }
  std::ostream& to = o.output ? file : out;
  try {
    if (o.game == "zork") {
      run_zork(o, to);
    } else if (o.game == "lode_runner") {
      run_lode_runner(o, to);
    } else if (o.game == "ali_baba") {
      run_ali_baba(o, to);
    } else if (o.game == "ultima1") {
      run_ultima1(o, to);
    } else {
      err << "game-run: no game " << o.game << " (zork, lode_runner, ali_baba, or ultima1)\n";
      return 2;
    }
  } catch (const std::exception& e) {
    err << "game-run: " << e.what() << '\n';
    return 1;
  }
  return 0;
}

}  // namespace c6502::sim::game_run
