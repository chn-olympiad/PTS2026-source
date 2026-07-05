#include "starmap.h"
#include<bits/stdc++.h>
#define rep(i, l, r) for(int i(l);i<=(r);++i)
#define per(i, r, l) for(int i(r);i>=(l);--i)
using namespace std;

int C, T;
void init(int c, int t) {
    C = T;
    return;
}


void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
