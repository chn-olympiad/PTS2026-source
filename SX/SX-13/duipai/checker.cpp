#include <bits/stdc++.h>
#include <time.h>
using namespace std;

int main() {
    system("g++ data-maker.cpp -o data -O2");
    // system("g++ test.cpp -o test -O2");
    // system("g++ baoli.cpp -o baoli -O2");
    system("g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -fsanitize=address,undefined,leak");
    int times=0;
    while(++times) {
        printf("#%d\n",times);
        system("./data > data.txt");
        if(system("./perm < data.txt")) break;
        // system("./test < data.txt > out.txt");
        // system("./baoli < data.txt > ans.txt");
        // if(system("diff out.txt ans.txt")) break;
    }
    return 0;
}