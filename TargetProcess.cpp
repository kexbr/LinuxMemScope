#include "TargetProcess.h"
#include <fstream>
#include <string>

TargetProcess::TargetProcess(int curpid) {
    pid = 0;
    is_valid = false;
    std::ifstream in("/proc/" + std::to_string(curpid) + "/maps");
    if (in.is_open()) {
        pid = curpid;
        is_valid = true;
        in.close();
        RefreshMap();
    }
}

bool TargetProcess::RefreshMap() {
    if (!is_valid) return false;
    mem_map.clear();
    std::ifstream in("/proc/" + std::to_string(pid) + "/maps");
    if (in.is_open()) {
        std::string s;
        while(getline(in, s)) {
            mem_map.emplace_back(s);
        }
        in.close();
        return true;
    } else {
        is_valid = false;
        return false;
    }
}

bool TargetProcess::RewriteAddresses(char* buf) const {
    for (auto reg : scan_results) {
        try {
            MemoryControl::WriteMemory(pid, reg, buf, sizeof(buf));
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    }
    return true;
}