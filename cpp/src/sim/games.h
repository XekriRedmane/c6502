// The scripts the games are played with and the machines they are
// played on. The games' files come from the reverse-engineering
// projects, which aren't part of this repository, through ZORK_DSK,
// LODE_RUNNER_DIR, ALI_BABA_DIR, and ULTIMA1_DIR.
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "binutils/elf.h"
#include "sim/ali_baba.h"
#include "sim/apple2.h"
#include "sim/cpu.h"
#include "sim/lode_runner.h"
#include "sim/prodos.h"
#include "sim/runtime.h"
#include "sim/ultima1.h"

namespace c6502::sim::games {

using Bytes = std::vector<std::uint8_t>;

// Returns the value of the environment variable `name`, or none when it
// isn't set or is empty.
std::optional<std::string> env(const char* name);

// Returns the bytes of the file at `path`. Throws `std::runtime_error`
// naming the path when it can't be read.
Bytes read_bytes(const std::string& path);
std::string read_text(const std::string& path);

// A session: the lines GETLN1 reads, and the keys RDKEY returns.
struct ZorkSession {
  std::string name;
  std::vector<std::string> lines;
  std::string keys;
};
const std::vector<ZorkSession>& zork_sessions();
const ZorkSession& zork_session(std::string_view name);

// A session's machine: the CPU, the hooks of the runtime the program was
// loaded with (none for the original), and the Apple II. The machine
// holds the CPU by reference, so it never moves.
struct ZorkRun {
  Cpu cpu;
  std::map<std::uint16_t, Hook> hooks;
  apple2::Apple2 machine{cpu};

  ZorkRun() = default;
  ZorkRun(const ZorkRun&) = delete;
  ZorkRun& operator=(const ZorkRun&) = delete;

  apple2::Stop run() { return machine.run(2'000'000'000, &hooks); }
};

// Returns Zork's own interpreter, which its boot loader reads from 26
// sectors of track 1 on into $0800.
Bytes zork_main(const Bytes& dsk);

// The original and the linked C program `exe`, on the stand-in Apple II
// as Zork's boot loader leaves it: the screen set up, DEBUG_JUMP an RTS,
// and SECTORS_PER_TRACK 16, with the game's disk in slot 6, drive 1,
// and an empty save disk in drive 2.
std::unique_ptr<ZorkRun> zork_original(const Bytes& dsk, const ZorkSession& session);
std::unique_ptr<ZorkRun> zork_program(std::string_view exe, const Bytes& dsk, const ZorkSession& session);

// The disk a script plays on (`lode_runner_disk`).
enum class LodeRunnerDisk { kMaster, kGame, kEditor };

// A script is the keys, and the GAME_MODE change that ends the run.
struct LodeRunnerScript {
  std::string name;
  std::vector<lode_runner::KeyPress> keys;
  std::uint8_t mode_before;
  std::uint8_t mode_after;
  LodeRunnerDisk disk;
  std::uint64_t max_cycles;
};
const std::vector<LodeRunnerScript>& lode_runner_scripts();
const LodeRunnerScript& lode_runner_script(std::string_view name);

// The files of lode_runner_reveng: main.bin (the original's 48K memory
// image), lode_runner.do (the game's disk, in DOS order), and main.asm.
struct LodeRunnerFiles {
  Bytes image;
  Bytes disk;
  std::map<std::int64_t, std::string> routines;
  static LodeRunnerFiles read(const std::string& dir);
};

// Returns the game's disk for a script. The master disk's high-score
// table holds scores from level 16 up, which no scripted game reaches,
// so the game runs on a copy with the table cleared. On the master disk
// the editor runs DONT_MANIPULATE_MASTER_DISK in place of each edit, so
// it runs on a copy that's a data disk, with the high-score sector's
// master flag cleared. Its table is kept, so that the game it plays gets
// no high score.
Bytes lode_runner_disk(const Bytes& master, LodeRunnerDisk disk);

// Returns a predicate that is true once GAME_MODE is `after`, having
// been `before`.
std::function<bool(const lode_runner::Machine&)> mode_change(std::uint8_t before, std::uint8_t after);

inline constexpr std::string_view kAliBabaDisk = "Ali Baba and the Forty Thieves (4am and san inc crack).dsk";

// A script is the keys, the disk swaps, and the KBD read at which the
// run ends. `events` is the number of events the original makes.
struct AliBabaScript {
  std::string name;
  std::vector<ali_baba::KeyPress> keys;
  int end;
  std::size_t events;
  std::vector<ali_baba::DiskSwap> swaps;
  std::uint64_t max_cycles = 4'000'000'000;
};
const std::vector<AliBabaScript>& ali_baba_scripts();
const AliBabaScript& ali_baba_script(std::string_view name);

// The files of ali_baba_reveng after its build.py, read once, and the
// scenario disk that the save script writes on the original.
class AliBabaFiles {
 public:
  explicit AliBabaFiles(const std::string& root);

  Bytes main_bin;
  Bytes disk;
  std::map<std::int64_t, ali_baba::Label> labels;
  std::map<std::int64_t, std::string> routines;

  // Returns the disks a script swaps in besides the game's: an
  // unformatted one for the save, and for the load, the one the save
  // script writes on the original.
  ali_baba::DiskImages disks(const AliBabaScript& script);
  const Bytes& scenario();

  // Returns the original ready to play `script`.
  std::unique_ptr<ali_baba::Machine> original(const AliBabaScript& script);
  // Returns the original after it has played `script`. Throws
  // `std::runtime_error` when the run doesn't end at the script's end.
  std::unique_ptr<ali_baba::Machine> run_original(const AliBabaScript& script);
  // Plays `script` on `machine`, an original, as `run_original` does.
  static void play_original(ali_baba::Machine& machine, const AliBabaScript& script);

 private:
  std::optional<Bytes> scenario_;
};

// The C program `exe`, linked by examples/ali_baba/ali_baba.ld, loaded
// over the original with the script's regions cleared, ready to play
// `script`.
std::unique_ptr<ali_baba::Machine> ali_baba_program(AliBabaFiles& files, const binutils::elf::ElfFile& exe,
                                                    const std::string& linker_script, const AliBabaScript& script);

inline constexpr std::string_view kUltima1Disk = "Ultima I - The Beginning (4am crack).dsk";

// A change to the player block of a script's save: `bytes` at `offset`.
struct Ultima1SaveEdit {
  std::size_t offset;
  std::vector<std::uint8_t> bytes;
};

// A script is the keys, the number of KBD reads after the program takes
// the last one at which the run ends, and the save on the player disk
// it starts with, if any (`ultima1_player_disk`).
struct Ultima1Script {
  std::string name;
  std::vector<ultima1::KeyPress> keys;
  int end;
  std::uint64_t max_cycles = 4'000'000'000;
  std::optional<std::vector<Ultima1SaveEdit>> save;
};
const std::vector<Ultima1Script>& ultima1_scripts();
const Ultima1Script& ultima1_script(std::string_view name);

// Returns the keys that `text` writes as words of the form GAP:KEY, where
// KEY is a character, RET, ESC, or SPC, or $ and two hex digits. Throws
// `std::runtime_error` for a word of any other form.
std::vector<ultima1::KeyPress> ultima1_keys(std::string_view text);

// Returns a predicate that is true once the program has taken every key
// of `keys` and read KBD `end` times since.
std::function<bool(const ultima1::Machine&)> ultima1_end(std::size_t keys, int end);

// Returns the volume /U1 of the game's disk in the reverse-engineering
// project at `root`.
prodos::Volume ultima1_volume(const std::string& root);

// Returns the player disk that `script` starts with: an empty one, or
// one whose U1.VARS is the player block that MI.U1 of `game` ships, the
// character Glinda, with the script's save edits.
prodos::Volume ultima1_player_disk(const prodos::Volume& game, const Ultima1Script& script);

// Returns the original ready to play `keys` from U1.SYSTEM, with
// `player` in drive 2.
std::unique_ptr<ultima1::Machine> ultima1_original(const prodos::Volume& game, std::optional<prodos::Volume> player,
                                                   std::vector<ultima1::KeyPress> keys);

// A program file of the game, the output sections of
// examples/ultima1/ultima1.ld that the C program's copy is written
// from, and the section of the file's part at $D000, which may be
// absent.
struct Ultima1File {
  std::string name;
  std::vector<std::string> sections;
  std::string over;
};
const std::vector<Ultima1File>& ultima1_files();

// The C program's files, from `exe`, the link of every unit of
// examples/ultima1 by ultima1.ld: `game` is the volume /U1 of
// `original` with the program files replaced, `read_with` the part at
// $D000 of each program file that has one, by its path, and `resident`
// what lies at $D000 throughout, the runtime's helpers. `copies` gives
// each file's output sections at the addresses they run at, which
// differ from where the file puts them for those the program copies.
struct Ultima1Port {
  prodos::Volume game;
  std::map<std::string, std::vector<ultima1::Placed>> read_with;
  std::vector<ultima1::Placed> resident;
  std::vector<ultima1::Machine::Copy> copies;
};
Ultima1Port ultima1_port(const prodos::Volume& original, const binutils::elf::ElfFile& exe);

// Returns the C program ready to play `keys` from U1.SYSTEM, with
// `player` in drive 2, and with U1.SYSTEM's part at $D000 and
// `resident` in memory, as for the original. The machine's owner of
// `resident` is `ultima1::Machine::kHelpers`.
std::unique_ptr<ultima1::Machine> ultima1_program(const Ultima1Port& port, std::optional<prodos::Volume> player,
                                                  std::vector<ultima1::KeyPress> keys);

// Returns the parts of MLI calls that differ between the original and
// the C program with the game's volume `game`: the program files of
// ultima1_files(), and the save file, which examples/ultima1 writes
// from its player block, whose address differs (engine_state.c).
ultima1::Departures ultima1_departures(const prodos::Volume& game);

}  // namespace c6502::sim::games
