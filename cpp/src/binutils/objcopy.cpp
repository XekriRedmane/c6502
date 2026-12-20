#include "binutils/objcopy.h"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <optional>

#include "errors.h"

namespace c6502::binutils::objcopy {

namespace {

CompileError objcopy_error(const std::string& message) {
  return CompileError("ObjcopyError", message);
}

std::string hex4(std::int64_t v) {
  static const char* const kDigits = "0123456789ABCDEF";
  std::string out = "$";
  for (int shift = 12; shift >= 0; shift -= 4) out += kDigits[(v >> shift) & 0xF];
  return out;
}

// An output section of an executable with the load address of its
// bytes.
struct Loaded {
  std::string name;
  std::int64_t load = 0;
  std::string bytes;
};

// Returns the output sections of `exe` that have bytes in memory, each
// with its segment's load address. `ld::executable` writes a segment
// for each such section, in the sections' order.
std::vector<Loaded> loaded_sections(const elf::ElfFile& exe) {
  std::vector<Loaded> out;
  std::size_t next = 0;
  for (const elf::SectionPtr& sec : exe.sections) {
    if ((sec->flags & elf::SHF_ALLOC) == 0 || sec->size() == 0) continue;
    if (next >= exe.segments.size() || exe.segments[next].vaddr != sec->addr) {
      throw objcopy_error("the executable has no segment for section " + sec->name);
    }
    const elf::Segment& seg = exe.segments[next++];
    out.push_back(Loaded{sec->name, seg.paddr,
                         sec->type == elf::SHT_NOBITS ? std::string() : sec->data});
  }
  return out;
}

}  // namespace

Binary binary(const elf::ElfFile& exe, const std::vector<std::string>& names) {
  const std::vector<Loaded> all = loaded_sections(exe);
  std::vector<const Loaded*> chosen;
  if (names.empty()) {
    for (const Loaded& l : all) {
      if (!l.bytes.empty()) chosen.push_back(&l);
    }
  } else {
    for (const std::string& name : names) {
      const auto it = std::find_if(all.begin(), all.end(), [&](const Loaded& l) { return l.name == name; });
      if (it == all.end()) {
        const bool empty = std::any_of(exe.sections.begin(), exe.sections.end(),
                                       [&](const elf::SectionPtr& s) { return s->name == name; });
        if (empty) continue;
        throw objcopy_error("the executable has no output section " + name);
      }
      if (it->bytes.empty()) {
        throw objcopy_error("output section " + name + " is NOLOAD, so it has no bytes to write");
      }
      chosen.push_back(&*it);
    }
  }
  Binary out;
  if (chosen.empty()) return out;
  std::sort(chosen.begin(), chosen.end(), [](const Loaded* a, const Loaded* b) { return a->load < b->load; });
  out.address = chosen.front()->load;
  for (std::size_t i = 0; i < chosen.size(); ++i) {
    const Loaded& l = *chosen[i];
    const std::int64_t at = l.load - out.address;
    if (at < static_cast<std::int64_t>(out.bytes.size())) {
      throw objcopy_error("output sections " + chosen[i - 1]->name + " and " + l.name +
                          " both have bytes at " + hex4(l.load));
    }
    out.bytes.resize(static_cast<std::size_t>(at), '\0');
    out.bytes += l.bytes;
  }
  return out;
}

int main(const std::vector<std::string>& argv, const nm::ReadFile& read_file, std::string& err) {
  const std::string usage = "usage: " + argv.at(0) + " -O binary [-j SECTION]... INPUT OUTPUT\n";
  std::optional<std::string> format;
  std::vector<std::string> names;
  std::vector<std::string> files;
  for (std::size_t i = 1; i < argv.size(); ++i) {
    const std::string& a = argv[i];
    if ((a == "-O" || a == "-j") && i + 1 < argv.size()) {
      if (a == "-O") {
        format = argv[++i];
      } else {
        names.push_back(argv[++i]);
      }
    } else if (a == "-h" || a == "--help") {
      err += usage;
      return 0;
    } else if (a.starts_with("-") && a != "-") {
      err += usage + argv[0] + ": error: unrecognized argument " + a + "\n";
      return 2;
    } else {
      files.push_back(a);
    }
  }
  if (format != "binary" || files.size() != 2) {
    err += usage + argv[0] + ": error: give -O binary, the input, and the output\n";
    return 2;
  }
  try {
    std::string data;
    try {
      data = read_file(files[0]);
    } catch (const nm::FileError& e) {
      err += argv[0] + ": " + e.message + "\n";
      return 1;
    }
    const Binary bin = binary(elf::read(data, files[0]), names);
    const std::string& out_path = files[1];
    std::ofstream out(std::filesystem::path(std::u8string(out_path.begin(), out_path.end())),
                      std::ios::binary);
    out.write(bin.bytes.data(), static_cast<std::streamsize>(bin.bytes.size()));
    if (!out) {
      err += argv[0] + ": " + out_path + ": can't be written\n";
      return 1;
    }
  } catch (const CompileError& e) {
    err += argv[0] + ": " + e.what() + "\n";
    return 1;
  }
  return 0;
}

}  // namespace c6502::binutils::objcopy
