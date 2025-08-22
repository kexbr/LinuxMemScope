#pragma once
#define _GNU_SOURCE
#include <iostream>
#include <stdexcept>
#include <stdio.h>
#include <vector>
#include <sys/uio.h>
#include <cstdint>

class MemoryControl {
   public:
    static bool ReadMemory(pid_t pid, uintptr_t addr, void* buf, size_t size);
    static bool WriteMemory(pid_t pid, uintptr_t addr, void* data, size_t size);

    template <class T>
    static std::vector<size_t> FindValues(const std::vector<char>& buf, const T& value) {
        std::vector<size_t> offsets;
        const size_t type_size = sizeof(T);
        if (buf.size() < type_size) {
            return offsets;
        }
        for (size_t i = 0; i <= buf.size() - type_size; ++i) {
            const T* value_ptr = reinterpret_cast<const T*>(&buf[i]);
            if (*value_ptr == value) {
                offsets.push_back(i);
            }
        }
        return offsets;
    }
};