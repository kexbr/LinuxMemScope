#pragma once

#include <string>
#include <cstdint>
#include <iostream>

class MemoryRegion {
   public:
    MemoryRegion() = default;
    explicit MemoryRegion(const std::string& maps_line);
    uintptr_t GetStartAddr() const {return start_addr;}
    uintptr_t GetEndAddr() const {return end_addr;}
    size_t GetSize() const {return end_addr - start_addr;}
    uintptr_t GetOffset() const {return offset;}

    bool CanRead() const {return is_readable;}
    bool CanWrite() const {return is_writable;}
    bool CanExecute() const {return is_executable;}
    bool IsPrivate() const {return is_private_mapping;}
    bool IsValid() const {return is_valid_region;}
    const std::string& GetPathName() const { return pathname; }
    bool Contains(const uintptr_t& addr) const;

    const std::string& GetPathName();
   private:
    uintptr_t start_addr;
    uintptr_t end_addr;
    uintptr_t offset;
    std::string pathname;
    bool is_readable;
    bool is_writable;
    bool is_executable;
    bool is_private_mapping;
    bool is_valid_region;
};