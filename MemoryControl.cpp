#include "MemoryControl.h"
#include <sstream>
bool MemoryControl::ReadMemory(pid_t pid, uintptr_t addr, void* buf, size_t size) {
    struct iovec res_iov;
    res_iov.iov_base = buf;
    res_iov.iov_len = size;
    struct iovec other_iov;
    other_iov.iov_base = reinterpret_cast<void*>(addr);
    other_iov.iov_len = size;
    ssize_t done = process_vm_readv(pid, &res_iov, 1, &other_iov, 1, 0);
    if (done == -1) {
        std::stringstream hexaddr;
        hexaddr << std::hex << addr;
        throw std::runtime_error("Something went wrong while scanning memory. " + hexaddr.str() + "Is the program have sudo rights?");
    } else {
        if (done != size) {
            std::cerr << "Scanned " << done << " of " << size << " bytes from address " << addr << std::endl;
        }
    }
    return true;
}

bool MemoryControl::WriteMemory(pid_t pid, uintptr_t addr, void* data, size_t size) {
    struct iovec to_write;
    to_write.iov_base = data;
    to_write.iov_len = size;
    struct iovec res_iov;
    res_iov.iov_base = reinterpret_cast<void*>(addr);
    res_iov.iov_len = size;
    ssize_t done = process_vm_writev(pid, &to_write, 1, &res_iov, 1, 0);
    if (done == -1) {
        throw std::runtime_error("Something went wrong while writing new data. Is the program have sudo rights?");
    } else {
        if (done != size) {
            std::cerr << "Wrote " << done << " of " << size << " bytes in address " << addr << std::endl;
        }
    }
    return true;
}


template std::vector<size_t> MemoryControl::FindValues<int>(const std::vector<char>&, const int&);
template std::vector<size_t> MemoryControl::FindValues<float>(const std::vector<char>&, const float&);
template std::vector<size_t> MemoryControl::FindValues<double>(const std::vector<char>&, const double&);
template std::vector<size_t> MemoryControl::FindValues<short>(const std::vector<char>&, const short&);