#include <cstdio>
#include <iostream>
using namespace std;

int main() {
    int t = 0;
    while (true) {
        system("./gen > in");
        if (system("./perm < in")) {
            puts("WA");
            break;
        }
        printf("AC #%d\n", ++t);
    }
    return 0;
}

// g++ -std=gnu++14 -O2 -static -Wall -Wextra -Wconversion -Wshadow -DXuYueming pai.cpp -o pai
