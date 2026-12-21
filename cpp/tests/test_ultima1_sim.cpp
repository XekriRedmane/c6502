// The cases of the stand-in MLI run everywhere. The cases that play the
// game run only with ULTIMA1_DIR set to the directory of
// https://github.com/XekriRedmane/ultima1_reveng, which holds the game's
// disk image.
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "doctest.h"
#include "game_case.h"
#include "sim/game_machine.h"
#include "sim/games.h"
#include "sim/prodos.h"
#include "sim/ultima1.h"

namespace {

namespace suite = c6502::suite;
namespace games = c6502::sim::games;
namespace elf = c6502::binutils::elf;
namespace prodos = c6502::sim::prodos;
namespace ultima1 = c6502::sim::ultima1;

const bool kNoFiles = !games::env("ULTIMA1_DIR").has_value();

using Memory = std::vector<std::uint8_t>;

// Writes `bytes` as block `block` of a DOS-order image, the inverse of
// `prodos::dsk_block`.
void put_block(prodos::Bytes& dsk, std::size_t block, const prodos::Bytes& bytes) {
  for (std::size_t half = 0; half < 2; ++half) {
    const std::size_t sector = static_cast<std::size_t>(prodos::kBlockSectors[block % 8][half]);
    const std::size_t at = ((block / 8) * 16 + sector) * 256;
    std::copy_n(bytes.begin() + static_cast<std::ptrdiff_t>(half * 256), 256,
                dsk.begin() + static_cast<std::ptrdiff_t>(at));
  }
}

// Writes directory entry `slot` of the volume directory's key block.
void put_entry(prodos::Bytes& dir, std::size_t slot, std::uint8_t storage, const std::string& name, std::uint8_t type,
               unsigned key, unsigned eof, unsigned aux) {
  std::uint8_t* e = dir.data() + 4 + slot * 0x27;
  e[0] = static_cast<std::uint8_t>(storage << 4 | name.size());
  std::copy(name.begin(), name.end(), e + 1);
  e[0x10] = type;
  e[0x11] = static_cast<std::uint8_t>(key & 0xFF);
  e[0x12] = static_cast<std::uint8_t>(key >> 8);
  e[0x15] = static_cast<std::uint8_t>(eof & 0xFF);
  e[0x16] = static_cast<std::uint8_t>(eof >> 8 & 0xFF);
  e[0x17] = static_cast<std::uint8_t>(eof >> 16);
  e[0x1E] = prodos::kAccessUnlocked;
  e[0x1F] = static_cast<std::uint8_t>(aux & 0xFF);
  e[0x20] = static_cast<std::uint8_t>(aux >> 8);
}

// Writes `text` as a ProDOS pathname, its length first, at `addr`.
void put_path(Memory& memory, std::uint16_t addr, const std::string& text) {
  memory[addr] = static_cast<std::uint8_t>(text.size());
  std::copy(text.begin(), text.end(), memory.begin() + addr + 1);
}

void put_word(Memory& memory, std::uint16_t addr, unsigned value) {
  memory[addr] = static_cast<std::uint8_t>(value & 0xFF);
  memory[addr + 1] = static_cast<std::uint8_t>(value >> 8);
}

unsigned word(const Memory& memory, std::uint16_t addr) { return memory[addr] | memory[addr + 1] << 8; }

// Where the calls below put the pathname, the parameter block, the file
// buffer, and the data.
constexpr std::uint16_t kPath = 0x0300;
constexpr std::uint16_t kParams = 0x0320;
constexpr std::uint16_t kFileBuffer = 0x1000;
constexpr std::uint16_t kData = 0x2000;

prodos::Mli test_mli() {
  prodos::Mli mli;
  prodos::Volume v;
  v.name = "TEST";
  v.files.push_back(prodos::File{"OLD", 0x06, 0x0800, prodos::kAccessUnlocked, {1, 2, 3, 4, 5}});
  mli.volumes.push_back(v);
  mli.prefix = "/TEST/";
  return mli;
}

std::uint8_t open(prodos::Mli& mli, Memory& memory, const std::string& path, std::uint16_t buffer = kFileBuffer) {
  put_path(memory, kPath, path);
  memory[kParams] = 3;
  put_word(memory, kParams + 1, kPath);
  put_word(memory, kParams + 3, buffer);
  return mli.call(memory, prodos::kOpen, kParams).error;
}

prodos::Call transfer(prodos::Mli& mli, Memory& memory, std::uint8_t number, std::uint8_t ref, std::uint16_t buffer,
                      unsigned request) {
  memory[kParams] = 4;
  memory[kParams + 1] = ref;
  put_word(memory, kParams + 2, buffer);
  put_word(memory, kParams + 4, request);
  return mli.call(memory, number, kParams);
}

std::uint8_t close(prodos::Mli& mli, Memory& memory, std::uint8_t ref) {
  memory[kParams] = 1;
  memory[kParams + 1] = ref;
  return mli.call(memory, prodos::kClose, kParams).error;
}

std::vector<std::string> load_paths(const ultima1::Machine& machine) {
  std::vector<std::string> out;
  for (const ultima1::Load& load : machine.loads) out.push_back(load.path);
  return out;
}

// Returns whether `want` appears in `paths` in its order, with other
// paths anywhere between.
bool in_order(const std::vector<std::string>& paths, const std::vector<std::string>& want) {
  auto at = paths.begin();
  for (const std::string& w : want) {
    at = std::find(at, paths.end(), w);
    if (at == paths.end()) return false;
    ++at;
  }
  return true;
}

std::unique_ptr<ultima1::Machine> play(const games::Ultima1Script& script, bool profiling = false) {
  const prodos::Volume game = games::ultima1_volume(*games::env("ULTIMA1_DIR"));
  std::unique_ptr<ultima1::Machine> machine =
      games::ultima1_original(game, games::ultima1_player_disk(game, script), script.keys);
  machine->profiling = profiling;
  const ultima1::End end = machine->run(script.max_cycles, games::ultima1_end(script.keys.size(), script.end));
  REQUIRE(ultima1::end_name(end) == ultima1::end_name(ultima1::End::kStop));
  return machine;
}

// Returns the units of examples/ultima1, for suite::build_example.
std::vector<std::string> port_units() {
  std::vector<std::string> out;
  for (const auto& entry : std::filesystem::directory_iterator(suite::repo_path("examples/ultima1"))) {
    const std::filesystem::path& p = entry.path();
    if (p.extension() == ".c") out.push_back(p.stem().string());
    if (p.extension() == ".asm") out.push_back(p.filename().string());
  }
  std::sort(out.begin(), out.end());
  return out;
}

const elf::ElfFile& port_exe() {
  static const elf::ElfFile e = [] {
    const suite::TempDir tmp;
    const std::string path =
        suite::build_example(tmp, "ultima1", port_units(), "ultima1.ld", suite::Helpers::kRuntimeLibrary);
    return elf::read(suite::read_file(path), path);
  }();
  return e;
}

// Checks that every cycle of the run is in the machine's profile, at an
// address with an owner.
void check_profile(const ultima1::Machine& m) {
  std::uint64_t total = 0;
  for (const auto& [owner, cycles] : m.profile) {
    for (const std::uint64_t c : cycles) total += c;
  }
  for (const auto& [charge, cycles] : m.helper_profile) total += cycles;
  CHECK(total == m.cpu.cycles);
  CHECK_FALSE(m.profile.contains(0));
  const auto helpers = std::find(m.owners.begin(), m.owners.end(), ultima1::Machine::kHelpers);
  if (helpers != m.owners.end()) {
    CHECK_FALSE(m.profile.contains(static_cast<std::size_t>(helpers - m.owners.begin())));
  }
}

// Plays `script` on the original and on the C program, and checks that
// the two make the same events, apart from the C program's departures,
// and leave the same files on the player disk, and that each profile
// holds every cycle of its run.
void compare(const games::Ultima1Script& script) {
  const prodos::Volume game = games::ultima1_volume(*games::env("ULTIMA1_DIR"));
  const std::unique_ptr<ultima1::Machine> original = play(script, true);
  check_profile(*original);
  const games::Ultima1Port port = games::ultima1_port(game, port_exe());
  const std::unique_ptr<ultima1::Machine> ours =
      games::ultima1_program(port, games::ultima1_player_disk(game, script), script.keys);
  ours->profiling = true;
  const ultima1::End end = ours->run(script.max_cycles, games::ultima1_end(script.keys.size(), script.end));
  CHECK(ultima1::end_name(end) == ultima1::end_name(ultima1::End::kStop));
  check_profile(*ours);
  const ultima1::Events& a = original->events;
  const ultima1::Events& b = ours->events;
  std::optional<std::size_t> i = ultima1::first_difference(a, b, games::ultima1_departures(game));
  if (!i && a.size() != b.size()) i = std::min(a.size(), b.size());
  if (i) {
    const std::map<std::int64_t, std::string> functions = c6502::sim::game::function_names(port_exe());
    std::string lines = "the programs differ at event " + std::to_string(*i) + " of " + std::to_string(a.size());
    for (std::size_t j = *i >= 3 ? *i - 3 : 0; j <= *i; ++j) {
      if (j < a.size()) lines += "\n  original: " + a.describe(j);
      if (j < b.size()) {
        lines += "\n  program:  " + b.describe(j) + " in " + c6502::sim::game::routine_at(functions, b.events[j].pc);
      }
    }
    FAIL(lines);
  }
  for (const prodos::File& file : original->mli.volume("U1.PLAYER").files) {
    INFO("the player disk's " << file.name);
    const prodos::File* same = ours->mli.volume("U1.PLAYER").find(file.name);
    REQUIRE(same != nullptr);
    CHECK(same->data == file.data);
  }
}

}  // namespace

TEST_CASE("prodos: read_volume reads a seedling and a sapling from a DOS-order image") {
  prodos::Bytes dsk(prodos::kDiskBlocks * prodos::kBlockBytes, 0);
  prodos::Bytes dir(prodos::kBlockBytes, 0);
  put_entry(dir, 0, 0xF, "DISK", 0, 0, 0, 0);
  put_entry(dir, 1, 1, "SMALL", 0x04, 7, 3, 0);
  put_entry(dir, 2, 2, "BIG.BIN", 0x06, 8, 600, 0x2000);
  put_block(dsk, 2, dir);
  // The sapling's index puts its data in blocks 9 and 13, and the
  // seedling's three bytes come first in block 7.
  prodos::Bytes index(prodos::kBlockBytes, 0);
  index[0] = 9;
  index[1] = 13;
  put_block(dsk, 8, index);
  prodos::Bytes small(prodos::kBlockBytes, 0xEE);
  small[0] = 'A';
  small[1] = 'B';
  small[2] = 'C';
  put_block(dsk, 7, small);
  prodos::Bytes first(prodos::kBlockBytes);
  prodos::Bytes second(prodos::kBlockBytes);
  for (std::size_t i = 0; i < prodos::kBlockBytes; ++i) {
    first[i] = static_cast<std::uint8_t>(i);
    second[i] = static_cast<std::uint8_t>(0xFF - i);
  }
  put_block(dsk, 9, first);
  put_block(dsk, 13, second);

  const prodos::Volume v = prodos::read_volume(dsk);
  CHECK(v.name == "DISK");
  REQUIRE(v.files.size() == 2);
  CHECK(v.files[0] == prodos::File{"SMALL", 0x04, 0, prodos::kAccessUnlocked, {'A', 'B', 'C'}});
  CHECK(v.files[1].name == "BIG.BIN");
  CHECK(v.files[1].aux == 0x2000);
  prodos::Bytes big = first;
  big.insert(big.end(), second.begin(), second.begin() + 88);
  CHECK(v.files[1].data == big);
}

TEST_CASE("prodos: read_volume refuses an image without a volume header") {
  const prodos::Bytes dsk(prodos::kDiskBlocks * prodos::kBlockBytes, 0);
  CHECK_THROWS_AS(prodos::read_volume(dsk), std::runtime_error);
}

TEST_CASE("prodos: the MLI creates, writes, and reads back a file") {
  prodos::Mli mli = test_mli();
  Memory memory(0x10000, 0);
  put_path(memory, kPath, "new");
  memory[kParams] = 7;
  put_word(memory, kParams + 1, kPath);
  memory[kParams + 3] = prodos::kAccessUnlocked;
  memory[kParams + 4] = 0x06;
  put_word(memory, kParams + 5, 0x4000);
  memory[kParams + 7] = 1;
  const prodos::Call create = mli.call(memory, prodos::kCreate, kParams);
  CHECK(create.error == prodos::kNoError);
  CHECK(create.path == "/TEST/NEW");
  CHECK(mli.call(memory, prodos::kCreate, kParams).error == prodos::kDuplicate);

  REQUIRE(open(mli, memory, "/test/new") == prodos::kNoError);
  const std::uint8_t ref = memory[kParams + 5];
  memory[kData] = 0x11;
  memory[kData + 1] = 0x22;
  memory[kData + 2] = 0x33;
  const prodos::Call write = transfer(mli, memory, prodos::kWrite, ref, kData, 3);
  CHECK(write.error == prodos::kNoError);
  CHECK(write.moved == 3);
  CHECK(word(memory, kParams + 6) == 3);
  CHECK(close(mli, memory, ref) == prodos::kNoError);
  CHECK(close(mli, memory, ref) == prodos::kBadRefNum);
  CHECK(mli.volume("TEST").find("NEW")->data == prodos::Bytes{0x11, 0x22, 0x33});
  CHECK(mli.volume("TEST").find("NEW")->aux == 0x4000);

  // A READ of more bytes than are left moves what's left, and the READ
  // after it returns END OF FILE.
  REQUIRE(open(mli, memory, "NEW") == prodos::kNoError);
  const std::uint8_t again = memory[kParams + 5];
  const prodos::Call read = transfer(mli, memory, prodos::kRead, again, 0x3000, 10);
  CHECK(read.error == prodos::kNoError);
  CHECK(read.moved == 3);
  CHECK(memory[0x3002] == 0x33);
  CHECK(transfer(mli, memory, prodos::kRead, again, 0x3000, 10).error == prodos::kEndOfFile);

  memory[kParams] = 2;
  memory[kParams + 1] = again;
  CHECK(mli.call(memory, prodos::kGetEof, kParams).error == prodos::kNoError);
  CHECK(word(memory, kParams + 2) == 3);
  CHECK(memory[prodos::Mli::kDevnum] == 0x60);
}

TEST_CASE("prodos: the MLI returns ProDOS's errors") {
  prodos::Mli mli = test_mli();
  Memory memory(0x10000, 0);
  CHECK(open(mli, memory, "MISSING") == prodos::kFileNotFound);
  CHECK(open(mli, memory, "/OTHER/OLD") == prodos::kVolumeNotFound);
  CHECK(open(mli, memory, "/TEST/A/OLD") == prodos::kPathNotFound);
  CHECK(open(mli, memory, "1BAD") == prodos::kBadPathname);
  CHECK(open(mli, memory, "OLD", 0x1080) == prodos::kBadBuffer);
  // The bitmap marks page $13 in use, the last of the four pages of a
  // buffer at $1000, so OPEN refuses the buffer.
  memory[prodos::Mli::kBitmap + 2] = 0x10;
  CHECK(open(mli, memory, "OLD", 0x1000) == prodos::kBadBuffer);
  memory[prodos::Mli::kBitmap + 2] = 0;
  CHECK(transfer(mli, memory, prodos::kRead, 1, kData, 1).error == prodos::kBadRefNum);
  REQUIRE(open(mli, memory, "OLD") == prodos::kNoError);
  CHECK(open(mli, memory, "OLD", 0x1400) == prodos::kFileOpen);

  mli.prefix.clear();
  CHECK(open(mli, memory, "OLD") == prodos::kBadPathname);
}

TEST_CASE("prodos: the MLI throws for a call it doesn't perform") {
  prodos::Mli mli = test_mli();
  Memory memory(0x10000, 0);
  CHECK_THROWS_AS(mli.call(memory, prodos::kReadBlock, kParams), std::runtime_error);
  // CREATE of a directory, storage type $D.
  put_path(memory, kPath, "DIR");
  memory[kParams] = 7;
  put_word(memory, kParams + 1, kPath);
  memory[kParams + 7] = 0x0D;
  CHECK_THROWS_AS(mli.call(memory, prodos::kCreate, kParams), std::runtime_error);
}

TEST_CASE("ultima1: game keys are written as GAP:KEY words") {
  const std::vector<ultima1::KeyPress> keys = games::ultima1_keys("100:SPC 30:$15 20:R 5:RET 1:ESC");
  REQUIRE(keys.size() == 5);
  CHECK(keys[0].gap == 100);
  CHECK(keys[0].key == 0x20);
  CHECK(keys[1].key == 0x15);
  CHECK(keys[2].key == 'R');
  CHECK(keys[3].key == 0x0D);
  CHECK(keys[4].key == 0x1B);
  CHECK_THROWS_AS(games::ultima1_keys("SPC"), std::runtime_error);
  CHECK_THROWS_AS(games::ultima1_keys("10:TAB"), std::runtime_error);
  CHECK_THROWS_AS(games::ultima1_keys("x:A"), std::runtime_error);
}

TEST_CASE("ultima1: the profile charges a helper's cycles to the call of the outermost helper") {
  ultima1::Machine m(c6502::sim::Cpu{}, prodos::Mli{}, {});
  // UNIT calls helper A twice, the first time through B. Helper B
  // calls a routine of UNIT's, which counts as UNIT's own.
  //
  //   UNIT  $0800  JSR $E000     6   A first time, through B
  //         $0803  LDY #3        2
  //         $0805  JSR $E010     6   B
  //         $0808  BRK
  //         $0900  LDX #2        2   called back by B
  //         $0902  RTS           6
  //   A     $E000  JSR $E010     6
  //         $E003  RTS           6
  //   B     $E010  LDA #1        2
  //         $E012  JSR $0900     6
  //         $E015  RTS           6
  const std::vector<std::pair<std::uint16_t, std::vector<std::uint8_t>>> code = {
      {0x0800, {0x20, 0x00, 0xE0, 0xA0, 0x03, 0x20, 0x10, 0xE0, 0x00}},
      {0x0900, {0xA2, 0x02, 0x60}},
      {0xE000, {0x20, 0x10, 0xE0, 0x60}},
      {0xE010, {0xA9, 0x01, 0x20, 0x00, 0x09, 0x60}},
  };
  for (const auto& [at, bytes] : code) std::copy(bytes.begin(), bytes.end(), m.cpu.memory.begin() + at);
  m.own("UNIT", 0x0800, 0x200);
  m.own(ultima1::Machine::kHelpers, 0xE000, 0x20);
  m.cpu.pc = 0x0800;
  m.profiling = true;
  CHECK(ultima1::end_name(m.run(1000)) == ultima1::end_name(ultima1::End::kBrk));
  check_profile(m);

  const auto unit = static_cast<std::size_t>(std::find(m.owners.begin(), m.owners.end(), "UNIT") - m.owners.begin());
  REQUIRE(m.profile.contains(unit));
  const std::vector<std::uint64_t>& own = m.profile.at(unit);
  CHECK(own[0x0800] == 6);
  CHECK(own[0x0803] == 2);
  CHECK(own[0x0805] == 6);
  CHECK(own[0x0900] == 4);
  CHECK(own[0x0902] == 12);
  const std::map<ultima1::Machine::HelperCharge, std::uint64_t> want = {
      {{unit, 0x0800, 0xE000}, 6}, {{unit, 0x0800, 0xE003}, 6}, {{unit, 0x0800, 0xE010}, 2},
      {{unit, 0x0800, 0xE012}, 6}, {{unit, 0x0800, 0xE015}, 6}, {{unit, 0x0805, 0xE010}, 2},
      {{unit, 0x0805, 0xE012}, 6}, {{unit, 0x0805, 0xE015}, 6},
  };
  CHECK(m.helper_profile == want);
}

TEST_CASE("ultima1: original: the title screen loads U1.INTRO and MAKE.INDATA" * doctest::skip(kNoFiles)) {
  const std::unique_ptr<ultima1::Machine> machine = play(games::ultima1_script("title"));
  CHECK(load_paths(*machine) == std::vector<std::string>{"/U1/U1.INTRO", "/U1/MAKE.INDATA"});
  CHECK(machine->display_set);
}

TEST_CASE("ultima1: original: a new character is saved and enters Britain" * doctest::skip(kNoFiles)) {
  const games::Ultima1Script& script = games::ultima1_script("new");
  const std::unique_ptr<ultima1::Machine> machine = play(script);
  CHECK(in_order(load_paths(*machine), {"/U1/U1.INTRO", "/U1/MAKE.INDATA", "/U1/MI.U1", "/U1/STUPH", "/U1/GEN",
                                        "/U1.PLAYER/U1.VARS", "/U1/OUT", "/U1/TWN", "/U1/TCMAPS"}));
  const prodos::File* vars = machine->mli.volume("U1.PLAYER").find("U1.VARS");
  REQUIRE(vars != nullptr);
  CHECK(vars->data.size() == 0x1CA);
  CHECK(machine->events.counts().at("MLI $CB") >= 1);

  // A second run takes the same keys at the same reads of KBD, so it
  // makes the same events.
  const std::unique_ptr<ultima1::Machine> again = play(script);
  CHECK(again->events.size() == machine->events.size());
  CHECK_FALSE(ultima1::first_difference(machine->events, again->events).has_value());
  CHECK(again->cpu.cycles == machine->cpu.cycles);
}

TEST_CASE("ultima1: program: a new character makes the original's events" * doctest::skip(kNoFiles)) {
  compare(games::ultima1_script("new"));
}

TEST_CASE("ultima1: program: the towns script makes the original's events" * doctest::skip(kNoFiles)) {
  compare(games::ultima1_script("towns"));
}

TEST_CASE("ultima1: program: the dungeon script makes the original's events" * doctest::skip(kNoFiles)) {
  compare(games::ultima1_script("dungeon"));
}

TEST_CASE("ultima1: program: the time machine script makes the original's events" * doctest::skip(kNoFiles)) {
  compare(games::ultima1_script("tm"));
}

TEST_CASE("ultima1: program: the space script makes the original's events" * doctest::skip(kNoFiles)) {
  compare(games::ultima1_script("space"));
}

TEST_CASE("ultima1: original: the space script lifts off and flies" * doctest::skip(kNoFiles)) {
  const std::unique_ptr<ultima1::Machine> machine = play(games::ultima1_script("space"));
  CHECK(in_order(load_paths(*machine), {"/U1/MI.U1", "/U1/GEN", "/U1.PLAYER/U1.VARS", "/U1/OUT", "/U1/SPA"}));
}
