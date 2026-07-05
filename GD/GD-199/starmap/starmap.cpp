#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

int glc;

void init(int c, int t) {
    glc = c;
    return;
}
vector<int> eves;
int pls[12];
void dfs(int dep, int n, int lst, int k) {
    if (dep == 0) {
        auto getID = [&](int u, int v) {
            if (u > v) swap(u, v);
            return (16 - u) * (u - 1) / 2 + (v - u - 1);
        };
        unsigned int d = 0;
        for (int i = 1; i <= k; ++i) for (int j = i + 1; j <= k; ++j)
            d |= 1 << getID(pls[i], pls[j]);
        eves.emplace_back(d);
    }
    for (int i = lst + 1; lst <= n - dep + 1; ++lst) {
        pls[dep] = i;
        dfs(dep - 1, n, i, k);
        pls[dep] = 0;
    }
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if (glc != 0) {
        while (m <= n*(n-1)/2) m += k*(k-1)/2;
        m -= k*(k-1)/2;
        int gzjqr = m % (k*(k-1)/2), gzjqr2 = n*(n-1)/2 - m;
        report(m + max(0, gzjqr2 - gzjqr));
        return;
    }
    unsigned int x = 0;
    auto getID = [&](int u, int v) {
        if (u > v) swap(u, v);
        return (16 - u) * (u - 1) / 2 + (v - u - 1);
    };
    eves.clear();
    dfs(k,n,0,k);
    queue<pair<unsigned int,int>> q;
    q.emplace(x, 0);
    int ans = m;
    while (!q.empty()) {
        auto u = q.front(); q.pop();
        for (auto op : eves) {

        }
    }
}
