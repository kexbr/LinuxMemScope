#include <iostream>
#include <sys/uio.h>
#include "Controller.h"
#include "MemoryRegion.h"
#include "MemoryControl.h"
#include "TargetProcess.h"
using namespace std;
int main() {
    cout << "Enter PID: " << endl;
    int pid;
    cin >> pid;
    TargetProcess proc(pid);
    int used = 0;
    cout << "Enter values. If there will be enough matches, enter change, and next value" << endl;
    while(1) {
        std::string s;
        cin >> s;
        if(s == "change") {
            int new_val;
            cin >> new_val;
            int* vall;
            vall = new int(new_val);
            char* buf = reinterpret_cast<char*>(vall);
            proc.RewriteAddresses(buf);
            cout << "Rewrote. Check the result" << endl;
        } else {
            int x = atoi(s.c_str());
            if (!used) {
                proc.InitialScan(x, true);
                used = 1;
            } else
            proc.FilterByValue(x);
        }
    }
}