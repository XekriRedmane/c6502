// ProDOS 8's file system and MLI, emulated at the level of the MLI's
// calls, for running a program that calls the MLI at $BF00 without
// ProDOS itself in memory.
//
// A volume is a flat list of files in memory, each with its bytes and
// the fields of its directory entry. `read_volume` reads one from a
// .dsk image in DOS 3.3 sector order, where ProDOS block b is on track
// b / 8 and its two halves are the DOS logical sectors
// `kBlockSectors[b % 8]`. The volume directory starts at block 2, and
// each of its blocks holds 13 entries of 39 bytes after the two link
// words, the first of them the volume's header.
//
//     entry   storage type << 4 | name length, the name (15 bytes),
//             file type, key block (2), blocks used (2), EOF (3),
//             creation date and time (4), version, minimum version,
//             access, aux type (2), modification date and time (4),
//             header pointer (2)
//
// A seedling file is its key block, a sapling's key block is an index
// of up to 256 data blocks (low bytes in its first half, high bytes in
// its second), and a tree's key block is an index of such index
// blocks. A block number of 0 in an index is a sparse block of zeros.
//
// `Mli::call` performs one call on the volumes, reading its parameter
// block from memory and writing the results there, as ProDOS 8 1.1.1's
// MLI does for each call that `Mli::do_call` handles. Pathnames are
// resolved against the prefix, letters are compared without case, and
// only the volumes' root directories exist.
#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace c6502::sim::prodos {

using Bytes = std::vector<std::uint8_t>;

inline constexpr std::array<std::array<int, 2>, 8> kBlockSectors = {
    {{0, 14}, {13, 12}, {11, 10}, {9, 8}, {7, 6}, {5, 4}, {3, 2}, {1, 15}}};
inline constexpr std::size_t kBlockBytes = 512;
inline constexpr std::size_t kDiskBlocks = 280;

// The MLI's call numbers.
inline constexpr std::uint8_t kReadBlock = 0x80;
inline constexpr std::uint8_t kWriteBlock = 0x81;
inline constexpr std::uint8_t kCreate = 0xC0;
inline constexpr std::uint8_t kDestroy = 0xC1;
inline constexpr std::uint8_t kSetFileInfo = 0xC3;
inline constexpr std::uint8_t kGetFileInfo = 0xC4;
inline constexpr std::uint8_t kOnline = 0xC5;
inline constexpr std::uint8_t kSetPrefix = 0xC6;
inline constexpr std::uint8_t kGetPrefix = 0xC7;
inline constexpr std::uint8_t kOpen = 0xC8;
inline constexpr std::uint8_t kRead = 0xCA;
inline constexpr std::uint8_t kWrite = 0xCB;
inline constexpr std::uint8_t kClose = 0xCC;
inline constexpr std::uint8_t kSetEof = 0xD0;
inline constexpr std::uint8_t kGetEof = 0xD1;

// The MLI's error codes.
inline constexpr std::uint8_t kNoError = 0x00;
inline constexpr std::uint8_t kNoDevice = 0x28;
inline constexpr std::uint8_t kWriteProtected = 0x2B;
inline constexpr std::uint8_t kBadPathname = 0x40;
inline constexpr std::uint8_t kTooManyFiles = 0x42;
inline constexpr std::uint8_t kBadRefNum = 0x43;
inline constexpr std::uint8_t kPathNotFound = 0x44;
inline constexpr std::uint8_t kVolumeNotFound = 0x45;
inline constexpr std::uint8_t kFileNotFound = 0x46;
inline constexpr std::uint8_t kDuplicate = 0x47;
inline constexpr std::uint8_t kVolumeFull = 0x48;
inline constexpr std::uint8_t kEndOfFile = 0x4C;
inline constexpr std::uint8_t kPositionOutOfRange = 0x4D;
inline constexpr std::uint8_t kAccessError = 0x4E;
inline constexpr std::uint8_t kFileOpen = 0x50;
inline constexpr std::uint8_t kBadBuffer = 0x56;

// The access bits. An unlocked file allows destroy, rename, write, and
// read.
inline constexpr std::uint8_t kAccessUnlocked = 0xC3;
inline constexpr std::uint8_t kAccessWrite = 0x02;
inline constexpr std::uint8_t kAccessRead = 0x01;
inline constexpr std::uint8_t kAccessDestroy = 0x80;

struct File {
  std::string name;
  std::uint8_t type = 0;
  std::uint16_t aux = 0;
  std::uint8_t access = kAccessUnlocked;
  Bytes data;
  bool operator==(const File&) const = default;
};

struct Volume {
  std::string name;
  // The device the volume is in, as the MLI numbers units: drive 2 sets
  // bit 7, and bits 4-6 hold the slot.
  std::uint8_t unit = 0x60;
  bool write_protected = false;
  std::vector<File> files;
  bool operator==(const Volume&) const = default;

  File* find(const std::string& file);
  // Returns the blocks the volume's files take, with the boot blocks,
  // the four directory blocks, and the bitmap.
  std::size_t blocks_used() const;
};

// Returns the 512 bytes of block `block` of a DOS-order .dsk image.
Bytes dsk_block(const Bytes& dsk, std::size_t block);

// Returns the volume on a DOS-order .dsk image, with the files of its
// root directory. Throws `std::runtime_error` when the image holds no
// ProDOS volume, or a file whose storage type isn't a seedling,
// sapling, or tree.
Volume read_volume(const Bytes& dsk);

// Returns the blocks a file of `size` bytes takes, its index blocks
// included.
std::size_t file_blocks(std::size_t size);

// A call of the MLI as `Mli::call` performed it: the call number, the
// parameter block's address, the pathname it named (if any) as it was
// resolved, the error, and the parameters that moved bytes.
struct Call {
  std::uint8_t number = 0;
  std::uint16_t params = 0;
  std::string path;
  std::uint8_t error = 0;
  std::uint16_t buffer = 0;
  std::uint16_t request = 0;
  std::uint16_t moved = 0;
};

class Mli {
 public:
  std::vector<Volume> volumes;
  // The prefix, "/U1/" for example, or empty when none is set.
  std::string prefix;
  // ProDOS's system bitmap at $BF58, which OPEN checks a file buffer
  // against.
  static constexpr std::uint16_t kBitmap = 0xBF58;
  static constexpr std::uint16_t kDevnum = 0xBF30;

  // Performs the call with number `number` and parameter block at
  // `params` on `memory`, and returns what it did. Throws
  // `std::runtime_error` for a call number this MLI doesn't perform, and
  // for a call on a directory or a storage type it doesn't model.
  Call call(std::vector<std::uint8_t>& memory, std::uint8_t number, std::uint16_t params);

  Volume& volume(const std::string& name);

 private:
  struct Open {
    std::size_t volume;
    std::string file;
    std::uint32_t mark = 0;
  };

  struct Resolved {
    std::size_t volume = 0;
    std::string file;
    std::string path;
  };
  // Resolves the pathname at `addr` against the prefix, as the volume's
  // index and the file's name (empty for the volume itself), or returns
  // the error.
  std::uint8_t resolve(const std::vector<std::uint8_t>& memory, std::uint16_t addr, Resolved& out) const;
  File& file_of(const Open& open);
  std::uint8_t do_call(std::vector<std::uint8_t>& memory, std::uint8_t number, std::uint16_t params, Call& c);

  std::map<std::uint8_t, Open> open_;
};

// Returns the upper-case form of a ProDOS name, with bit 7 of each
// character cleared.
std::string upper(const std::string& name);

}  // namespace c6502::sim::prodos
