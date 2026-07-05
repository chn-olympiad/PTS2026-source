#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
namespace {
    const int N = 1e6 + 10;
    int du[N];
};
void init(int c, int t) { return; }
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for (int i = 0; i < n; i++) du[i] = 0;
    int s = 0;
    for (int i = 0; i < m; i++) du[u[i]] ^= 1, du[v[i]] ^= 1;
    for (int i = 0; i < n; i++) s += du[i];
    int ans = n * (n - 1) / 2;
    if ((k & 1)) ans -= ((n & 1) ? (s) : (n - s)) / 2;
    report(ans);
}
