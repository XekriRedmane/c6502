#include "sim/ultima1.h"

#include <algorithm>
#include <cstdio>
#include <stdexcept>
#include <string_view>

#include "sim/cpu_run.h"

namespace c6502::sim::ultima1 {

namespace {

constexpr std::uint16_t kRomMachid = 0xFBB3;
constexpr std::uint8_t kIIPlus = 0xEA;
constexpr std::uint16_t kGpDevnum = 0xBF30;
constexpr std::uint16_t kGpDevcnt = 0xBF31;
constexpr std::uint16_t kGpDevlst = 0xBF32;
constexpr std::uint16_t kGpMachid = 0xBF98;
// A II Plus with 64K.
constexpr std::uint8_t kMachid = 0x60;
// The Disk II's Q6 and Q7 switches in slot 6, through which a program
// reads and writes the disk's nibbles.
constexpr std::uint16_t kDiskData = 0xC0EC;

// The Monitor's zero page.
constexpr std::uint16_t kWndlft = 0x20;
constexpr std::uint16_t kWndwdth = 0x21;
constexpr std::uint16_t kWndtop = 0x22;
constexpr std::uint16_t kWndbtm = 0x23;
constexpr std::uint16_t kCh = 0x24;
constexpr std::uint16_t kCv = 0x25;
constexpr std::uint16_t kBasl = 0x28;
constexpr std::uint16_t kBash = 0x29;
constexpr std::uint16_t kStatus = 0x48;
constexpr std::uint16_t kInvflg = 0x32;
constexpr std::uint16_t kCsw = 0x36;
constexpr std::uint16_t kKsw = 0x38;
constexpr std::uint16_t kA1 = 0x3C;
constexpr std::uint16_t kA2 = 0x3E;
constexpr std::uint16_t kA4 = 0x42;

constexpr std::string_view kSystemPath = "/U1/U1.SYSTEM";

std::string hex(unsigned value, int digits) {
  char buf[16];
  std::snprintf(buf, sizeof buf, "%0*X", digits, value);
  return buf;
}

// Returns the address of the first byte of text line `row` of page 1.
unsigned text_line(unsigned row) { return 0x400 + 0x80 * (row % 8) + 40 * (row / 8); }

std::uint32_t crc_of(const std::vector<std::uint8_t>& memory, std::uint16_t at, std::size_t n) {
  std::string bytes;
  for (std::size_t i = 0; i < n; ++i) bytes += static_cast<char>(memory[static_cast<std::uint16_t>(at + i)]);
  return cpu_run::crc32(bytes);
}

std::string event_name(std::uint32_t code) {
  if (code >= kMliEvent) return "MLI $" + hex(code - kMliEvent, 2);
  if (code >= kRomEvent) {
    const auto it = rom_names().find(static_cast<std::uint16_t>(code - kRomEvent));
    return it != rom_names().end() ? it->second : "$" + hex(code - kRomEvent, 4);
  }
  return "$" + hex(code, 4);
}

}  // namespace

const std::map<std::uint16_t, std::string>& rom_names() {
  static const std::map<std::uint16_t, std::string> names = {
      {kInit, "INIT"},   {kSettxt, "SETTXT"}, {kTabv, "TABV"},     {kHome, "HOME"},     {kWait, "WAIT"},
      {kCrout, "CROUT"}, {kPrbyte, "PRBYTE"}, {kCout, "COUT"},     {kMove, "MOVE"},     {kSetkbd, "SETKBD"},
      {kSetvid, "SETVID"},
  };
  return names;
}

std::string end_name(End end) {
  switch (end) {
    case End::kCycles: return "cycles";
    case End::kStop: return "stop";
    case End::kBrk: return "brk";
  }
  return "?";
}

std::string Events::describe(std::size_t i) const {
  const Event& e = events.at(i);
  const std::uint32_t code = e.code >> 1;
  std::string what;
  if (code >= kMliEvent) {
    const prodos::Call& c = mli.at(i).call;
    what = event_name(code) + " " + c.path + " returning $" + hex(c.error, 2);
    if (c.number == prodos::kRead || c.number == prodos::kWrite) {
      what += " ($" + hex(c.moved, 4) + " of $" + hex(c.request, 4) + " bytes at $" + hex(c.buffer, 4) + ", CRC " +
              hex(mli.at(i).data, 8) + ")";
    }
  } else if (code >= kRomEvent) {
    what = event_name(code) + " with A=$" + hex(e.arg, 2);
  } else {
    what = std::string((e.code & 1) != 0 ? "write" : "read") + " " + event_name(code);
  }
  return "#" + std::to_string(i) + " " + what + " at PC $" + hex(e.pc, 4) + ", cycle " + std::to_string(e.cycles) +
         ", pages " + hex(e.pages, 8);
}

std::map<std::string, std::size_t> Events::counts() const {
  std::map<std::string, std::size_t> out;
  for (const Event& e : events) {
    const std::uint32_t code = e.code >> 1;
    std::string key = event_name(code);
    if (code < kRomEvent) key += (e.code & 1) != 0 ? " write" : " read";
    ++out[key];
  }
  return out;
}

std::optional<std::size_t> first_difference(const Events& a, const Events& b, const Departures& departures) {
  const std::size_t common = std::min(a.size(), b.size());
  for (std::size_t i = 0; i < common; ++i) {
    const Event& x = a.events[i];
    const Event& y = b.events[i];
    if (x.code != y.code || x.pages != y.pages || x.arg != y.arg) return i;
    const auto mx = a.mli.find(i);
    if (mx == a.mli.end()) continue;
    const prodos::Call& cx = mx->second.call;
    const prodos::Call& cy = b.mli.at(i).call;
    if (cx.path != cy.path || cx.error != cy.error) return i;
    const bool program = cx.number == prodos::kRead && departures.program_files.contains(cx.path);
    const bool elsewhere = cx.number == prodos::kWrite && departures.written_from_elsewhere.contains(cx.path);
    if (!elsewhere && cx.buffer != cy.buffer) return i;
    if (!program && (cx.request != cy.request || cx.moved != cy.moved || mx->second.data != b.mli.at(i).data)) {
      return i;
    }
  }
  return std::nullopt;
}

Machine::Machine(Cpu cpu_in, prodos::Mli mli_in, std::vector<KeyPress> keys)
    : cpu(std::move(cpu_in)), mli(std::move(mli_in)), keys_(std::move(keys)) {
  const std::pair<std::uint16_t, void (Machine::*)()> routines[] = {
      {kCout, &Machine::cout},     {kCrout, &Machine::crout},   {kPrbyte, &Machine::prbyte},
      {kHome, &Machine::home},     {kTabv, &Machine::tabv},     {kSettxt, &Machine::settxt},
      {kInit, &Machine::init},     {kSetkbd, &Machine::setkbd}, {kSetvid, &Machine::setvid},
      {kMove, &Machine::move},     {kWait, &Machine::wait},
  };
  for (const auto& [addr, routine] : routines) {
    hooks.emplace(addr, [this, addr = addr, routine = routine]() { rom(addr, routine); });
  }
  hooks.emplace(kMli, [this]() { mli_call(); });
  for (const auto& [addr, routine] : routines) own("ROM", addr, 1);
  own("MLI", kMli, 1);
  // The write callback watches the pages' memory, which has no soft
  // switches, so it only clears the marks of the bytes a program file
  // put there.
  cpu.set_io(kPages, kPagesEnd - 1, {}, [this](std::uint16_t addr, std::uint8_t) {
    if (file_bytes_[addr - kPages] != 0) mark_file_bytes(addr, 1, false);
  });
}

void Machine::own(const std::string& name, std::uint16_t address, std::size_t n) {
  auto it = std::find(owners.begin(), owners.end(), name);
  if (it == owners.end()) it = owners.insert(owners.end(), name);
  const auto index = static_cast<std::size_t>(it - owners.begin());
  const auto set = [&](std::uint16_t at, std::size_t count, std::uint16_t shift) {
    for (std::size_t i = 0; i < count; ++i) {
      const auto a = static_cast<std::uint16_t>(at + i);
      owner_[a] = index;
      owner_shift_[a] = shift;
    }
  };
  set(address, n, 0);
  for (const Copy& c : copies) {
    if (c.file == name) set(c.address, c.n, static_cast<std::uint16_t>(c.source - c.address));
  }
}

void Machine::mark_file_bytes(std::uint16_t address, std::size_t n, bool from_file) {
  for (std::size_t i = 0; i < n; ++i) {
    const auto at = static_cast<std::uint16_t>(address + i);
    if (at < kPages || at >= kPagesEnd) continue;
    std::uint8_t& mark = file_bytes_[at - kPages];
    file_byte_count_ += static_cast<std::size_t>(from_file) - mark;
    mark = from_file ? 1 : 0;
  }
}

std::uint32_t Machine::pages_crc() {
  if (file_byte_count_ == 0) return pages_crc_(cpu.memory);
  std::string bytes(cpu.memory.begin() + kPages, cpu.memory.begin() + kPagesEnd);
  for (std::size_t i = 0; i < bytes.size(); ++i) {
    if (file_bytes_[i] != 0) bytes[i] = 0;
  }
  return cpu_run::crc32(bytes);
}

void Machine::record(std::uint32_t code, std::uint16_t pc, std::uint16_t arg) {
  const std::uint32_t pages = display_set ? pages_crc() : 0;
  events.events.push_back(Event{code, pages, arg, pc, cpu.cycles});
  if (on_event) on_event(cpu);
}

void Machine::access(const game::SwitchAccess& sw, std::uint16_t pc) {
  const std::uint16_t addr = sw.address;
  const bool reads = (sw.access & game::kReadAccess) != 0;
  const bool writes = (sw.access & game::kWriteAccess) != 0;
  if (addr >= kDiskData && addr < kDiskData + 4) {
    throw std::runtime_error("the program at $" + hex(pc, 4) + " touched the Disk II's switch $" + hex(addr, 4) +
                             ", which the stand-in machine doesn't have");
  }
  if ((addr & 0xF0) == 0x50) display_set = true;
  const unsigned page = addr & 0xF0;
  const bool heard = !(page == 0x00 && unheard_kbd_reads.contains(pc));
  if (reads && heard) record(std::uint32_t{addr} << 1, pc);
  if (writes) record(std::uint32_t{addr} << 1 | 1, pc);
  std::uint8_t& mem = cpu.memory[addr];
  if (page == 0x00) {
    if (reads && heard) {
      if ((kbd_latch & 0x80) == 0 && keys_taken < keys_.size() && reads_since_key >= keys_[keys_taken].gap) {
        kbd_latch = keys_[keys_taken].key | 0x80;
      }
      ++kbd_reads;
      ++reads_since_key;
    }
    mem = kbd_latch;
  } else if (page == 0x10) {
    if ((kbd_latch & 0x80) != 0) {
      ++keys_taken;
      reads_since_key = 0;
    }
    kbd_latch &= 0x7F;
    mem = kbd_latch;
  } else if (page == 0x50) {
    const unsigned index = addr & 0x0F;
    if (index < 8) {
      const bool on = (index & 1) != 0;
      if (index < 2) {
        text = on;
      } else if (index < 4) {
        mixed = on;
      } else if (index < 6) {
        page2 = on;
      } else {
        hires = on;
      }
    }
    mem = 0;
  } else {
    mem = 0;
  }
}

std::uint16_t Machine::caller() const {
  const std::vector<std::uint8_t>& mem = cpu.memory;
  const unsigned ret = mem[0x100 + ((cpu.sp + 1) & 0xFF)] | mem[0x100 + ((cpu.sp + 2) & 0xFF)] << 8;
  return static_cast<std::uint16_t>((ret - 2) & 0xFFFF);
}

void Machine::rts() {
  cpu.rts();
  cpu.cycles += 6;
}

void Machine::rom(std::uint16_t addr, void (Machine::*routine)()) {
  const std::uint16_t arg = addr == kCout || addr == kTabv || addr == kWait ? cpu.a : 0;
  record((kRomEvent + addr) << 1, caller(), arg);
  (this->*routine)();
  rts();
}

void Machine::mli_call() {
  const std::uint16_t from = caller();
  std::vector<std::uint8_t>& mem = cpu.memory;
  const auto at = static_cast<std::uint16_t>(from + 3);
  const std::uint8_t number = mem[at];
  const auto params = static_cast<std::uint16_t>(mem[static_cast<std::uint16_t>(at + 1)] |
                                                 mem[static_cast<std::uint16_t>(at + 2)] << 8);
  MliRecord r;
  r.call = mli.call(mem, number, params);
  if (number == prodos::kRead && r.call.error == prodos::kNoError) {
    mark_file_bytes(r.call.buffer, r.call.moved, program_files.contains(r.call.path));
  }
  if ((number == prodos::kRead || number == prodos::kWrite) && r.call.error == prodos::kNoError) {
    r.data = crc_of(mem, r.call.buffer, r.call.moved);
  }
  record((kMliEvent + number) << 1, from, r.call.error);
  events.mli[events.size() - 1] = r;
  if (number == prodos::kRead && r.call.error == prodos::kNoError) {
    loads.push_back(Load{events.size() - 1, r.call.path, r.call.buffer, r.call.moved});
    const std::string name = r.call.path.substr(r.call.path.rfind('/') + 1);
    if (program_files.contains(r.call.path)) own(name, r.call.buffer, r.call.moved);
    if (const auto it = read_with.find(r.call.path); it != read_with.end()) {
      for (const Placed& p : it->second) {
        std::copy(p.bytes.begin(), p.bytes.end(), mem.begin() + p.address);
        own(name, p.address, p.bytes.size());
      }
    }
  }
  cpu.a = r.call.error;
  cpu.p = static_cast<std::uint8_t>((cpu.p & ~0x83) | (cpu.a & 0x80) | (cpu.a == 0 ? 0x02 : 0x01));
  cpu.sp = static_cast<std::uint8_t>(cpu.sp + 2);
  cpu.pc = static_cast<std::uint16_t>(at + 3);
  cpu.cycles += 6;
}

// VTAB: BASL and BASH address line CV of the window, from WNDLFT.
void Machine::vtab() {
  std::vector<std::uint8_t>& mem = cpu.memory;
  const unsigned base = text_line(mem[kCv]) + mem[kWndlft];
  mem[kBasl] = static_cast<std::uint8_t>(base & 0xFF);
  mem[kBash] = static_cast<std::uint8_t>(base >> 8);
}

// Clears the window from column CH of line CV to its end, as CLEOP1
// does, and leaves BASL at line CV.
void Machine::clear_window() {
  std::vector<std::uint8_t>& mem = cpu.memory;
  for (unsigned row = mem[kCv]; row < mem[kWndbtm]; ++row) {
    const unsigned base = text_line(row) + mem[kWndlft];
    for (unsigned col = row == mem[kCv] ? mem[kCh] : 0; col < mem[kWndwdth]; ++col) mem[base + col] = 0xA0;
  }
  vtab();
}

// SCROLL: moves the window's lines up one and clears its bottom line.
void Machine::scroll() {
  std::vector<std::uint8_t>& mem = cpu.memory;
  for (unsigned row = mem[kWndtop]; row + 1 < mem[kWndbtm]; ++row) {
    const unsigned to = text_line(row) + mem[kWndlft];
    const unsigned from = text_line(row + 1) + mem[kWndlft];
    for (unsigned col = 0; col < mem[kWndwdth]; ++col) mem[to + col] = mem[from + col];
  }
  const unsigned last = text_line(mem[kWndbtm] - 1u) + mem[kWndlft];
  for (unsigned col = 0; col < mem[kWndwdth]; ++col) mem[last + col] = 0xA0;
  vtab();
}

// Stores `c` at the cursor and moves the cursor on, or for CR and LF
// moves it to the next line, which a character in the window's last
// column does too. A move past the window's bottom line scrolls it.
void Machine::put(std::uint8_t c) {
  std::vector<std::uint8_t>& mem = cpu.memory;
  if (c != 0x8D && c != 0x8A) {
    mem[(mem[kBasl] | mem[kBash] << 8) + mem[kCh]] = c;
    ++mem[kCh];
    if (mem[kCh] < mem[kWndwdth]) return;
    c = 0x8D;
  }
  if (c == 0x8D) mem[kCh] = 0;
  ++mem[kCv];
  if (mem[kCv] < mem[kWndbtm]) {
    vtab();
    return;
  }
  --mem[kCv];
  scroll();
}

// COUT1's VIDOUT: a character below $80 or from $A0 up is stored at the
// cursor, after the AND with INVFLG of one from $A0 up. Of the control
// characters, CR and LF move the cursor and the others are ignored,
// except BS and BEL, which have no stand-in.
void Machine::cout1(std::uint8_t c) {
  if (c >= 0xA0) c &= cpu.memory[kInvflg];
  if (c >= 0xA0 || c < 0x80) {
    put(c);
  } else if (c == 0x8D || c == 0x8A) {
    put(c);
  } else if (c == 0x88 || c == 0x87) {
    throw std::runtime_error("COUT1 of $" + hex(c, 2) + ", which the stand-in Monitor doesn't print");
  }
}

void Machine::cout() {
  const unsigned csw = cpu.memory[kCsw] | cpu.memory[kCsw + 1] << 8;
  if (csw != kCout1) {
    throw std::runtime_error("COUT through CSW $" + hex(csw, 4) + ", which isn't COUT1");
  }
  cout1(cpu.a);
}

void Machine::crout() {
  cpu.a = 0x8D;
  cout();
}

void Machine::prbyte() {
  const unsigned byte = cpu.a;
  const unsigned digits[] = {byte >> 4, byte & 0x0F};
  for (const unsigned digit : digits) {
    cpu.a = static_cast<std::uint8_t>(digit < 10 ? 0xB0 + digit : 0xB7 + digit);
    cout();
  }
}

void Machine::home() {
  cpu.memory[kCv] = cpu.memory[kWndtop];
  cpu.memory[kCh] = 0;
  clear_window();
}

void Machine::tabv() {
  cpu.memory[kCv] = cpu.a;
  vtab();
}

// SETTXT: text mode, page 1, and the full window, with the cursor on the
// last line.
void Machine::settxt() {
  std::vector<std::uint8_t>& mem = cpu.memory;
  text = true;
  page2 = false;
  mem[kWndtop] = 0;
  mem[kWndlft] = 0;
  mem[kWndwdth] = 40;
  mem[kWndbtm] = 24;
  mem[kCv] = 23;
  vtab();
}

void Machine::init() {
  cpu.memory[kStatus] = 0;
  hires = false;
  settxt();
}

void Machine::setkbd() {
  cpu.memory[kKsw] = kKeyin & 0xFF;
  cpu.memory[kKsw + 1] = kKeyin >> 8;
}

void Machine::setvid() {
  cpu.memory[kCsw] = kCout1 & 0xFF;
  cpu.memory[kCsw + 1] = kCout1 >> 8;
}

// MOVE: copies A1 through A2 to A4, each address offset by Y, leaving A1
// one past A2, A4 past the copy, A = 0, and the carry set.
void Machine::move() {
  std::vector<std::uint8_t>& mem = cpu.memory;
  const auto word = [&mem](std::uint16_t zp) -> unsigned { return mem[zp] | mem[zp + 1] << 8; };
  unsigned a1 = word(kA1);
  const unsigned a2 = word(kA2);
  unsigned a4 = word(kA4);
  for (;;) {
    mark_file_bytes(static_cast<std::uint16_t>(a4 + cpu.y), 1, false);
    mem[(a4 + cpu.y) & 0xFFFF] = mem[(a1 + cpu.y) & 0xFFFF];
    const bool last = a1 >= a2;
    a1 = (a1 + 1) & 0xFFFF;
    a4 = (a4 + 1) & 0xFFFF;
    if (last) break;
  }
  mem[kA1] = static_cast<std::uint8_t>(a1 & 0xFF);
  mem[kA1 + 1] = static_cast<std::uint8_t>(a1 >> 8);
  mem[kA4] = static_cast<std::uint8_t>(a4 & 0xFF);
  mem[kA4 + 1] = static_cast<std::uint8_t>(a4 >> 8);
  cpu.a = 0;
  cpu.p = static_cast<std::uint8_t>((cpu.p & ~0x80) | 0x03);
}

// WAIT: A = 0, with N and V clear and Z and C set, after the ROM's time.
void Machine::wait() {
  cpu.cycles += game::wait_cycles()[cpu.a];
  cpu.a = 0;
  cpu.p = static_cast<std::uint8_t>((cpu.p & ~0xC0) | 0x03);
}

End Machine::run(std::uint64_t max_cycles, const std::function<bool(const Machine&)>& stop) {
  std::size_t n_events = events.size();
  const auto stopped = [&]() {
    if (!stop || events.size() == n_events) return false;
    n_events = events.size();
    return stop(*this);
  };
  const auto found = std::find(owners.begin(), owners.end(), kHelpers);
  const std::optional<std::size_t> helpers =
      found == owners.end() ? std::nullopt : std::optional(static_cast<std::size_t>(found - owners.begin()));
  const auto count = [this, helpers](std::uint16_t pc, std::uint8_t sp, std::uint64_t before) {
    if (!profiling) return;
    const Site here{owner_[pc], static_cast<std::uint16_t>(pc + owner_shift_[pc]), sp};
    const std::uint64_t spent = cpu.cycles - before;
    if (here.owner == helpers) {
      if (!helper_call_ && last_) helper_call_ = last_;
    } else if (helper_call_ && sp >= helper_call_->sp) {
      helper_call_.reset();
    }
    last_ = here;
    if (here.owner == helpers && helper_call_) {
      helper_profile[{helper_call_->owner, helper_call_->address, here.address}] += spent;
      return;
    }
    std::vector<std::uint64_t>& cycles = profile[here.owner];
    if (cycles.empty()) cycles.resize(0x10000);
    cycles[here.address] += spent;
  };
  while (cpu.cycles < max_cycles) {
    const std::uint16_t pc = cpu.pc;
    const std::uint8_t sp = cpu.sp;
    const std::uint64_t before = cpu.cycles;
    if (const auto it = hooks.find(pc); it != hooks.end()) {
      it->second();
      count(pc, sp, before);
      if (stopped()) return End::kStop;
      continue;
    }
    seen[pc] = 1;
    const std::uint8_t op = cpu.memory[pc];
    if (op == 0x00) return End::kBrk;
    if (const std::optional<game::SwitchAccess> sw = game::soft_switch_access(cpu)) access(*sw, pc);
    cpu.step();
    ++instructions;
    count(pc, sp, before);
    if (after_step) after_step(cpu, op);
    if (stopped()) return End::kStop;
  }
  return End::kCycles;
}

Cpu entry_cpu(const prodos::Bytes& system) {
  Cpu cpu;
  std::vector<std::uint8_t>& mem = cpu.memory;
  if (kEntry + system.size() > 0xBF00) throw std::runtime_error("the system file doesn't fit below $BF00");
  std::copy(system.begin(), system.end(), mem.begin() + kEntry);
  mem[kSysPath] = static_cast<std::uint8_t>(kSystemPath.size());
  for (std::size_t i = 0; i < kSystemPath.size(); ++i) mem[kSysPath + 1 + i] = static_cast<std::uint8_t>(kSystemPath[i]);
  mem[kGpDevnum] = kGameUnit;
  mem[kGpDevcnt] = 1;
  mem[kGpDevlst] = kGameUnit;
  mem[kGpDevlst + 1] = kPlayerUnit;
  // Pages $00, $01, and $04-$07 (the zero page, the stack, and text page
  // 1) are in use, and so is $BF, the global page.
  mem[prodos::Mli::kBitmap] = 0xCF;
  mem[prodos::Mli::kBitmap + 0x17] = 0x01;
  mem[kGpMachid] = kMachid;
  mem[kRomMachid] = kIIPlus;
  mem[kWndwdth] = 40;
  mem[kWndbtm] = 24;
  mem[kBash] = 0x04;
  mem[kInvflg] = 0xFF;
  mem[kCsw] = kCout1 & 0xFF;
  mem[kCsw + 1] = kCout1 >> 8;
  mem[kKsw] = kKeyin & 0xFF;
  mem[kKsw + 1] = kKeyin >> 8;
  cpu.a = 0;
  cpu.x = 0;
  cpu.y = 0;
  cpu.sp = 0xFF;
  cpu.p = 0x30;
  cpu.pc = kEntry;
  return cpu;
}

prodos::Mli entry_mli(prodos::Volume game, std::optional<prodos::Volume> player) {
  prodos::Mli mli;
  game.unit = kGameUnit;
  mli.volumes.push_back(std::move(game));
  if (player) {
    player->unit = kPlayerUnit;
    mli.volumes.push_back(std::move(*player));
  }
  mli.prefix = "/U1/";
  return mli;
}

prodos::Volume blank_player_disk() {
  prodos::Volume v;
  v.name = "U1.PLAYER";
  v.unit = kPlayerUnit;
  return v;
}

}  // namespace c6502::sim::ultima1
