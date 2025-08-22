#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>
#include <fstream>
#include "MemoryRegion.h"
#include "MemoryControl.h"

class TargetProcess {
   public:
    explicit TargetProcess(int pid);
    bool RefreshMap();

    const std::vector<uintptr_t>& GetScanResults() const { return scan_results; }
    int GetPID() const { return pid; }

    template<class T>
    bool InitialScan(const T& value, bool writable_only = true) {
        if (!RefreshMap()) {
            std::cerr << "ERROR: Failed to refresh memory map. Does process " << pid << " exist?" << std::endl;
            return false;
        }
        scan_results.clear();
        for (const auto &reg : mem_map) {
            if (writable_only && !reg.CanWrite()) {
                continue;
            }
            if (reg.GetSize() == 0 || !reg.CanRead()) {
                continue;
            }
            const std::string& pathname = reg.GetPathName();
            if (!pathname.empty() && pathname[0] == '[' && pathname != "[heap]" && pathname != "[stack]") {
                continue;
            }
            std::vector<char> local_buf(reg.GetSize());
            try {
                if (!MemoryControl::ReadMemory(pid, reg.GetStartAddr(), local_buf.data(), reg.GetSize())) {
                    continue;
                }
            } catch (const std::runtime_error &e) {
                continue;
            }
            std::vector<size_t> ans = MemoryControl::FindValues(local_buf, value);
            for (size_t addr : ans) {
                uintptr_t real_ans = addr + reg.GetStartAddr();
                scan_results.push_back(real_ans);
            }
        }
        std::cout << "Scan completed. Found " << scan_results.size() << " occurencies" << std::endl;
        return true;
    }

    template<class T>
    bool FilterByValue(const T& new_value) {
        if (scan_results.empty()) {
            std::cout << "Cannot filter, no previous results." << std::endl;
            return false;
        }
        std::vector<uintptr_t> new_scan_results;
        T buffer;
        for (uintptr_t addr : scan_results) {
            try {
                if (MemoryControl::ReadMemory(pid, addr, &buffer, sizeof(T))) {
                    if (buffer == new_value) {
                        new_scan_results.push_back(addr);
                    }
                }
            } catch (const std::runtime_error &e) {
                continue;
            }
        }
        std::cout << "Found " << new_scan_results.size() << " occurencies from previous " << scan_results.size() << " occurencies" << std::endl;
        scan_results = new_scan_results;
        return true;
    }

    bool RewriteAddresses(char* buf) const;

   private:
    int pid;
    std::string name;
    std::vector<MemoryRegion> mem_map;
    std::vector<uintptr_t> scan_results;
    bool is_valid;
};