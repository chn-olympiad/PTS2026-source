// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
// void report(int c);
// void invert(std::vector<int> s);
void init(int c, int t) {
    // Do nothing
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    vector<int> deg(n + 1, 0);
    for (int i : u) deg[i]++;
    for (int i : v) deg[i]++;
    vector<int> D(n + 1, n - 1);
    if (k & 1) {
        for (int i = 1; i <= n; i++) {
            if ((deg[i] & 1) ^ ((n - 1) & 1))
                D[i] = n - 2;
            else D[i] = n - 1;
        }
    }
    int M = 0;
    for (int i = 1; i <= n; i++)
        M += D[i];
    M >>= 1;
    if (!((k * (k - 1)) >> 1 & 1) && ((M & 1) ^ (m & 1))) M--;
    report(M);
}
/**
星图铺就的,未必是归途。
但有人循着它,便不算迷路。
**/
