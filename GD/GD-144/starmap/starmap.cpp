#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t) {}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    vector<vector<int>> g(n);
    for (int i = 0; i < m; i++) {
        g[u[i]].emplace_back(v[i]);
        g[v[i]].emplace_back(u[i]);
    }

    report(n * (n - 1) / 2);
}