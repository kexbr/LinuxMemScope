#include "MemoryRegion.h"
#include<sstream>

MemoryRegion::MemoryRegion(const std::string& maps_line) {
    std::stringstream in(maps_line);
    char dash;
    uintptr_t start, end;
    in >> std::hex >> start >> dash >> end;
    if (in.fail() || dash != '-') {
        return;
    }
    start_addr = start;
    end_addr = end;
    std::string flags;
    in >> flags;
    if (flags.size() != 4) {
        return;
    }
    if (flags[0] == 'r') {
        is_readable = true;
    }
    if (flags[1] == 'w') {
        is_writable = true;
    }
    if (flags[2] == 'x') {
        is_executable = true;
    }
    if (flags[3] == 'p') {
        is_private_mapping = true;
    }
    uintptr_t off;
    in >> std::hex >> off;
    this->offset = off;
    std::string dev, inode;
    in >> dev >> inode;
    in >> std::ws;
    std::string path;
    getline(in, path);
    this->pathname = path;
    this->is_valid_region = true;
    return;
}

bool MemoryRegion::Contains(const uintptr_t& addr) const {
    if (start_addr <= addr && addr <= end_addr) return true;
    return false;
}
