#pragma once
#include <iostream>
#include <exception>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>
#include <fstream>
#include <array>
#include "TargetProcess.h"

class Process {
    public:
    int pid;
    std::string pname;
};

class Controller {
    public:
     static std::vector<int> GetAllPIDs();
     static std::vector<Process> GetAllProcesses();
    private:
     static std::string execCommand(const char* cmd);
 };