#include <iostream>
#include <string>

int main() {
    int cur = 0;
    std::string s;
    while(1) {
        std::getline(std::cin, s);
        cur++;
        std::cout << "current value is " << cur << std::endl;
    }
}