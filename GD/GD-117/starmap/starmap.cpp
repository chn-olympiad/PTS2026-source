#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 5e3 + 5;
int G[N][N];
int _case;
void init(int c, int t) {
    freopen("starmap.in", "r", stdin);
    freopen("starmap.out", "w", stdout);
    _case = c;
}
void func(int i, int j, int k) {
    G[i][j] ^= 1, G[j][i] ^= 1;
    G[j][k] ^= 1, G[k][j] ^= 1;
    G[k][i] ^= 1, G[i][k] ^= 1;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) G[i][j] = 0;
    for (int i = 0; i < m; i++)
        G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
    vector<vector<int>> cand[2], lst;
    while (p) {
        bool fl0 = 0;
        vector<int> cd;
        for (int i = 1; i <= n; i++) if (p)
            for (int j = i + 1; j <= n; j++) if (p)
                for (int k = j + 1; k <= n; k++) if (p) {
                    int t = G[i][j] + G[j][k] + G[k][i];
                    if (t == 0) {
                        func(i, j, k);
                        lst.push_back({i, j, k}), fl0 = 1;
                        p--;
                    } else if (t == 1) cd = {i, j, k};
                }
        if (!fl0) lst.push_back(cd), func(cd[0], cd[1], cd[2]), p--;
    }
    int ans = 0;
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (G[i][j]) ans++;
    report(ans);
    for (const auto &val : lst) invert(val);
    return;
}
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static