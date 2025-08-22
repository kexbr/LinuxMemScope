#include "Controller.h"

std::string Controller::execCommand(const char* cmd) {
    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
    if (!pipe) {
        throw std::runtime_error(
            "Cannot use " + std::string(cmd) + " command. Does the programm have sudo rights?");
    }

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}

std::vector<int> Controller::GetAllPIDs() {
    std::string ls_proc = execCommand("ls /proc/");
    std::vector<int> ids;
    int cur = 0;
    for (const auto& i : ls_proc) {
        if (i - '0' >= 0 && i - '0' <= 9) {
            cur *= 10;
            cur += i - '0';
        } else {
            if (cur != 0) {
                ids.push_back(cur);
            }
            cur = 0;
        }
    }
    if (cur) {
        ids.push_back(cur);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

std::vector<Process> Controller::GetAllProcesses() {
    std::vector<Process> procs;
    std::vector<int> IDs = GetAllPIDs();
    for (auto i : IDs) {
        std::ifstream in("/proc/" + std::to_string(i) + "/status");
        if (in.is_open()) {
            std::vector<std::string> strs;
            while(!in.eof()) {
                std::string s;
                getline(in, s);
                strs.emplace_back(std::move(s));
            }
            Process proc;
            for (auto str : strs) {
                if (str.size() > 6 && str.substr(0, 5) == "Name:") {
                    proc.pname = str.substr(6, str.size() - 6 + 1);
                }
                if (str.size() > 5 && str.substr(0, 4) == "Pid:") {
                    proc.pid = atoi(str.substr(5, str.size() - 5 + 1).c_str());
                }
            }
            procs.push_back(proc);
        }
        in.close();
    }
    return procs;
}