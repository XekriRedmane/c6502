#include "sim/prodos.h"

#include <algorithm>
#include <cstdio>
#include <stdexcept>

namespace c6502::sim::prodos {

namespace {

constexpr std::size_t kSectorBytes = 256;
constexpr std::size_t kEntryBytes = 0x27;
constexpr std::size_t kEntriesPerBlock = 13;
constexpr std::size_t kMaxOpen = 8;
// The root directory's 4 blocks hold 52 entries, the first of them the
// volume's header.
constexpr std::size_t kMaxFiles = 4 * kEntriesPerBlock - 1;
// The boot blocks, the four directory blocks, and the bitmap.
constexpr std::size_t kSystemBlocks = 7;

constexpr std::uint8_t kSeedling = 1;
constexpr std::uint8_t kSapling = 2;
constexpr std::uint8_t kTree = 3;
constexpr std::uint8_t kVolumeHeader = 0xF;

unsigned word(const std::vector<std::uint8_t>& memory, std::uint16_t addr) {
  return memory[addr] | memory[static_cast<std::uint16_t>(addr + 1)] << 8;
}

void put_word(std::vector<std::uint8_t>& memory, std::uint16_t addr, unsigned value) {
  memory[addr] = static_cast<std::uint8_t>(value & 0xFF);
  memory[static_cast<std::uint16_t>(addr + 1)] = static_cast<std::uint8_t>(value >> 8 & 0xFF);
}

bool valid_name(const std::string& name) {
  if (name.empty() || name.size() > 15 || name[0] < 'A' || name[0] > 'Z') return false;
  return std::all_of(name.begin(), name.end(),
                     [](char c) { return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.'; });
}

std::uint8_t storage_type(std::size_t size) {
  if (size <= kBlockBytes) return kSeedling;
  if (size <= 256 * kBlockBytes) return kSapling;
  return kTree;
}

// Returns data block `n` of the file whose key block is `key`.
Bytes file_block(const Bytes& dsk, std::uint8_t storage, unsigned key, std::size_t n) {
  const auto index_entry = [&dsk](unsigned index_block, std::size_t i) -> unsigned {
    const Bytes index = dsk_block(dsk, index_block);
    return index[i] | index[256 + i] << 8;
  };
  unsigned block = 0;
  if (storage == kSeedling) {
    if (n != 0) throw std::runtime_error("a seedling file has one block");
    block = key;
  } else if (storage == kSapling) {
    block = index_entry(key, n);
  } else {
    const unsigned index = index_entry(key, n / 256);
    block = index == 0 ? 0 : index_entry(index, n % 256);
  }
  if (block == 0) return Bytes(kBlockBytes, 0);
  return dsk_block(dsk, block);
}

}  // namespace

std::string upper(const std::string& name) {
  std::string out;
  for (const char c : name) {
    char d = static_cast<char>(c & 0x7F);
    if (d >= 'a' && d <= 'z') d = static_cast<char>(d - 'a' + 'A');
    out += d;
  }
  return out;
}

File* Volume::find(const std::string& file) {
  for (File& f : files) {
    if (f.name == file) return &f;
  }
  return nullptr;
}

std::size_t file_blocks(std::size_t size) {
  const std::size_t data = std::max<std::size_t>(1, (size + kBlockBytes - 1) / kBlockBytes);
  switch (storage_type(size)) {
    case kSeedling: return 1;
    case kSapling: return data + 1;
    default: return data + (data + 255) / 256 + 1;
  }
}

std::size_t Volume::blocks_used() const {
  std::size_t n = kSystemBlocks;
  for (const File& f : files) n += file_blocks(f.data.size());
  return n;
}

Bytes dsk_block(const Bytes& dsk, std::size_t block) {
  if (block >= kDiskBlocks || dsk.size() < kDiskBlocks * kBlockBytes) {
    throw std::runtime_error("block " + std::to_string(block) + " is outside the disk image");
  }
  Bytes out;
  const std::size_t track = block / 8;
  for (const int sector : kBlockSectors[block % 8]) {
    const auto at = static_cast<std::ptrdiff_t>((track * 16 + static_cast<std::size_t>(sector)) * kSectorBytes);
    out.insert(out.end(), dsk.begin() + at, dsk.begin() + at + static_cast<std::ptrdiff_t>(kSectorBytes));
  }
  return out;
}

Volume read_volume(const Bytes& dsk) {
  Volume volume;
  unsigned block = 2;
  bool header = true;
  while (block != 0) {
    const Bytes dir = dsk_block(dsk, block);
    for (std::size_t i = 0; i < kEntriesPerBlock; ++i) {
      const std::uint8_t* e = dir.data() + 4 + i * kEntryBytes;
      const std::uint8_t storage = e[0] >> 4;
      const std::string name(reinterpret_cast<const char*>(e + 1), e[0] & 0x0F);
      if (header) {
        if (storage != kVolumeHeader) throw std::runtime_error("the disk image holds no ProDOS volume");
        volume.name = name;
        header = false;
        continue;
      }
      if (storage == 0) continue;
      if (storage != kSeedling && storage != kSapling && storage != kTree) {
        throw std::runtime_error("the file " + name + " has storage type " + std::to_string(storage) +
                                 ", which isn't a seedling, sapling, or tree");
      }
      File f;
      f.name = name;
      f.type = e[0x10];
      f.access = e[0x1E];
      f.aux = static_cast<std::uint16_t>(e[0x1F] | e[0x20] << 8);
      const unsigned key = e[0x11] | e[0x12] << 8;
      const std::size_t eof = e[0x15] | e[0x16] << 8 | e[0x17] << 16;
      for (std::size_t n = 0; f.data.size() < eof; ++n) {
        const Bytes b = file_block(dsk, storage, key, n);
        f.data.insert(f.data.end(), b.begin(), b.begin() + static_cast<std::ptrdiff_t>(std::min(kBlockBytes, eof - f.data.size())));
      }
      volume.files.push_back(std::move(f));
    }
    block = dir[2] | dir[3] << 8;
  }
  return volume;
}

Volume& Mli::volume(const std::string& name) {
  for (Volume& v : volumes) {
    if (v.name == name) return v;
  }
  throw std::out_of_range("the MLI has no volume named " + name);
}

std::uint8_t Mli::resolve(const std::vector<std::uint8_t>& memory, std::uint16_t addr, Resolved& out) const {
  const std::size_t length = memory[addr];
  std::string text;
  for (std::size_t i = 0; i < length; ++i) text += static_cast<char>(memory[static_cast<std::uint16_t>(addr + 1 + i)]);
  text = upper(text);
  if (text.empty() || text[0] != '/') {
    if (prefix.empty()) return kBadPathname;
    text = prefix + text;
  }
  out.path = text;
  std::vector<std::string> parts;
  std::size_t start = 1;
  while (start <= text.size()) {
    std::size_t end = text.find('/', start);
    if (end == std::string::npos) end = text.size();
    parts.push_back(text.substr(start, end - start));
    start = end + 1;
  }
  if (!parts.empty() && parts.back().empty()) parts.pop_back();
  if (parts.empty()) return kBadPathname;
  for (const std::string& p : parts) {
    if (!valid_name(p)) return kBadPathname;
  }
  std::optional<std::size_t> v;
  for (std::size_t i = 0; i < volumes.size(); ++i) {
    if (volumes[i].name == parts[0]) v = i;
  }
  if (!v) return kVolumeNotFound;
  if (parts.size() > 2) return kPathNotFound;
  out.volume = *v;
  out.file = parts.size() == 2 ? parts[1] : "";
  return kNoError;
}

File& Mli::file_of(const Open& open) {
  File* f = volumes[open.volume].find(open.file);
  if (f == nullptr) throw std::logic_error("an open file is missing from its volume");
  return *f;
}

Call Mli::call(std::vector<std::uint8_t>& memory, std::uint8_t number, std::uint16_t params) {
  Call c;
  c.number = number;
  c.params = params;
  c.error = do_call(memory, number, params, c);
  return c;
}

std::uint8_t Mli::do_call(std::vector<std::uint8_t>& memory, std::uint8_t number, std::uint16_t params, Call& c) {
  const auto p = [params](unsigned off) { return static_cast<std::uint16_t>(params + off); };
  const auto path_at = [&](unsigned off, Resolved& r) {
    const std::uint8_t err = resolve(memory, static_cast<std::uint16_t>(word(memory, p(off))), r);
    c.path = r.path;
    if (err == kNoError) memory[kDevnum] = volumes[r.volume].unit;
    return err;
  };
  const auto open_file = [&](std::uint8_t ref, Open*& out) -> std::uint8_t {
    const auto it = open_.find(ref);
    if (it == open_.end()) return kBadRefNum;
    out = &it->second;
    memory[kDevnum] = volumes[out->volume].unit;
    return kNoError;
  };
  switch (number) {
    case kGetPrefix: {
      const std::uint16_t buf = static_cast<std::uint16_t>(word(memory, p(1)));
      memory[buf] = static_cast<std::uint8_t>(prefix.size());
      for (std::size_t i = 0; i < prefix.size(); ++i) {
        memory[static_cast<std::uint16_t>(buf + 1 + i)] = static_cast<std::uint8_t>(prefix[i]);
      }
      return kNoError;
    }
    case kSetPrefix: {
      const std::uint16_t path = static_cast<std::uint16_t>(word(memory, p(1)));
      if (memory[path] == 0) {
        prefix.clear();
        return kNoError;
      }
      Resolved r;
      if (const std::uint8_t err = path_at(1, r)) return err;
      if (!r.file.empty()) {
        if (volumes[r.volume].find(r.file) == nullptr) return kFileNotFound;
        throw std::runtime_error("SET_PREFIX names the file " + r.path +
                                 ", and the stand-in MLI has no directories but the volumes'");
      }
      prefix = "/" + volumes[r.volume].name + "/";
      return kNoError;
    }
    case kGetFileInfo: {
      Resolved r;
      if (const std::uint8_t err = path_at(1, r)) return err;
      const Volume& v = volumes[r.volume];
      for (unsigned off = 3; off < 0x12; ++off) memory[p(off)] = 0;
      if (r.file.empty()) {
        memory[p(3)] = kAccessUnlocked;
        memory[p(4)] = 0x0F;
        put_word(memory, p(5), kDiskBlocks);
        memory[p(7)] = kVolumeHeader;
        put_word(memory, p(8), static_cast<unsigned>(v.blocks_used()));
        return kNoError;
      }
      const File* f = volumes[r.volume].find(r.file);
      if (f == nullptr) return kFileNotFound;
      memory[p(3)] = f->access;
      memory[p(4)] = f->type;
      put_word(memory, p(5), f->aux);
      memory[p(7)] = storage_type(f->data.size());
      put_word(memory, p(8), static_cast<unsigned>(file_blocks(f->data.size())));
      return kNoError;
    }
    case kSetFileInfo: {
      Resolved r;
      if (const std::uint8_t err = path_at(1, r)) return err;
      Volume& v = volumes[r.volume];
      File* f = v.find(r.file);
      if (f == nullptr) return kFileNotFound;
      if (v.write_protected) return kWriteProtected;
      f->access = memory[p(3)];
      f->type = memory[p(4)];
      f->aux = static_cast<std::uint16_t>(word(memory, p(5)));
      return kNoError;
    }
    case kCreate: {
      Resolved r;
      if (const std::uint8_t err = path_at(1, r)) return err;
      Volume& v = volumes[r.volume];
      if (r.file.empty()) return kDuplicate;
      if (v.find(r.file) != nullptr) return kDuplicate;
      if (memory[p(7)] != kSeedling) {
        throw std::runtime_error("CREATE of " + r.path + " with storage type " + std::to_string(memory[p(7)]) +
                                 ", and the stand-in MLI makes only seedling files");
      }
      if (v.write_protected) return kWriteProtected;
      if (v.files.size() >= kMaxFiles) return 0x49;
      if (v.blocks_used() + 1 > kDiskBlocks) return kVolumeFull;
      File f;
      f.name = r.file;
      f.access = memory[p(3)];
      f.type = memory[p(4)];
      f.aux = static_cast<std::uint16_t>(word(memory, p(5)));
      v.files.push_back(std::move(f));
      return kNoError;
    }
    case kDestroy: {
      Resolved r;
      if (const std::uint8_t err = path_at(1, r)) return err;
      Volume& v = volumes[r.volume];
      File* f = v.find(r.file);
      if (f == nullptr) return kFileNotFound;
      for (const auto& [_, o] : open_) {
        if (o.volume == r.volume && o.file == r.file) return kFileOpen;
      }
      if (v.write_protected) return kWriteProtected;
      if ((f->access & kAccessDestroy) == 0) return kAccessError;
      std::erase_if(v.files, [&r](const File& g) { return g.name == r.file; });
      return kNoError;
    }
    case kOpen: {
      Resolved r;
      if (const std::uint8_t err = path_at(1, r)) return err;
      if (r.file.empty()) {
        throw std::runtime_error("OPEN of the volume " + r.path + ", whose directory the stand-in MLI doesn't model");
      }
      if (volumes[r.volume].find(r.file) == nullptr) return kFileNotFound;
      for (const auto& [_, o] : open_) {
        if (o.volume == r.volume && o.file == r.file) return kFileOpen;
      }
      if (open_.size() >= kMaxOpen) return kTooManyFiles;
      const unsigned buf = word(memory, p(3));
      if ((buf & 0xFF) != 0) return kBadBuffer;
      for (unsigned page = buf >> 8; page < (buf >> 8) + 4; ++page) {
        if (page >= 0xBF || (memory[kBitmap + page / 8] & (0x80 >> (page % 8))) != 0) return kBadBuffer;
      }
      std::uint8_t ref = 1;
      while (open_.count(ref) != 0) ++ref;
      open_[ref] = Open{r.volume, r.file, 0};
      memory[p(5)] = ref;
      return kNoError;
    }
    case kRead:
    case kWrite: {
      Open* o = nullptr;
      if (const std::uint8_t err = open_file(memory[p(1)], o)) return err;
      File& f = file_of(*o);
      c.path = "/" + volumes[o->volume].name + "/" + f.name;
      c.buffer = static_cast<std::uint16_t>(word(memory, p(2)));
      c.request = static_cast<std::uint16_t>(word(memory, p(4)));
      put_word(memory, p(6), 0);
      if (number == kRead) {
        if ((f.access & kAccessRead) == 0) return kAccessError;
        if (c.request == 0) return kNoError;
        if (o->mark >= f.data.size()) return kEndOfFile;
        const std::size_t n = std::min<std::size_t>(c.request, f.data.size() - o->mark);
        for (std::size_t i = 0; i < n; ++i) memory[static_cast<std::uint16_t>(c.buffer + i)] = f.data[o->mark + i];
        o->mark += static_cast<std::uint32_t>(n);
        c.moved = static_cast<std::uint16_t>(n);
      } else {
        Volume& v = volumes[o->volume];
        if (v.write_protected) return kWriteProtected;
        if ((f.access & kAccessWrite) == 0) return kAccessError;
        const std::size_t end = o->mark + c.request;
        if (end > f.data.size()) {
          const std::size_t more = file_blocks(end) - file_blocks(f.data.size());
          if (v.blocks_used() + more > kDiskBlocks) return kVolumeFull;
          f.data.resize(end, 0);
        }
        for (std::size_t i = 0; i < c.request; ++i) f.data[o->mark + i] = memory[static_cast<std::uint16_t>(c.buffer + i)];
        o->mark = static_cast<std::uint32_t>(end);
        c.moved = c.request;
      }
      put_word(memory, p(6), c.moved);
      return kNoError;
    }
    case kClose: {
      const std::uint8_t ref = memory[p(1)];
      if (ref == 0) {
        open_.clear();
        return kNoError;
      }
      if (open_.erase(ref) == 0) return kBadRefNum;
      return kNoError;
    }
    case kGetEof:
    case kSetEof: {
      Open* o = nullptr;
      if (const std::uint8_t err = open_file(memory[p(1)], o)) return err;
      File& f = file_of(*o);
      c.path = "/" + volumes[o->volume].name + "/" + f.name;
      if (number == kGetEof) {
        put_word(memory, p(2), static_cast<unsigned>(f.data.size() & 0xFFFF));
        memory[p(4)] = static_cast<std::uint8_t>(f.data.size() >> 16);
        return kNoError;
      }
      if (volumes[o->volume].write_protected) return kWriteProtected;
      const std::size_t eof = word(memory, p(2)) | memory[p(4)] << 16;
      f.data.resize(eof, 0);
      o->mark = std::min<std::uint32_t>(o->mark, static_cast<std::uint32_t>(eof));
      return kNoError;
    }
    case kOnline: {
      const std::uint8_t unit = memory[p(1)];
      const std::uint16_t buf = static_cast<std::uint16_t>(word(memory, p(2)));
      if (unit == 0) {
        throw std::runtime_error("ONLINE of every unit, which the stand-in MLI doesn't perform");
      }
      for (unsigned i = 0; i < 16; ++i) memory[static_cast<std::uint16_t>(buf + i)] = 0;
      for (const Volume& v : volumes) {
        if (v.unit != (unit & 0xF0)) continue;
        memory[buf] = static_cast<std::uint8_t>(v.unit | v.name.size());
        for (std::size_t i = 0; i < v.name.size(); ++i) {
          memory[static_cast<std::uint16_t>(buf + 1 + i)] = static_cast<std::uint8_t>(v.name[i]);
        }
        memory[kDevnum] = v.unit;
        return kNoError;
      }
      memory[buf] = unit & 0xF0;
      memory[static_cast<std::uint16_t>(buf + 1)] = kNoDevice;
      return kNoDevice;
    }
    default: break;
  }
  char buf[8];
  std::snprintf(buf, sizeof buf, "$%02X", number);
  throw std::runtime_error(std::string("the program made MLI call ") + buf +
                           ", which the stand-in MLI doesn't perform");
}

}  // namespace c6502::sim::prodos
