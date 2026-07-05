#include <bits/stdc++.h>
#include "starmap.h"

void init(int c, int t){ return; }
const int N = 505;
std::bitset<N> G[N];

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
    for(int i = 1; i <= n; i++) G[i].reset();
    for(int i = 0; i < m; i++) G[u[i]][v[i]] = G[v[i]][u[i]] = true;
    std::vector<std::vector<int>> V, RES; int e = m, ans = 0;
    auto dfs = [&](const auto& self, int d) -> void {
        if(e > ans) ans = e, RES = V;
        if(d == p) return;
        for(int i = 0; i < (1 << n); i++){
            if(__builtin_popcount(i) != k) continue;
            std::vector<int> now;
            for(int j = 1; j <= n; j++){
                if(!(i >> (j - 1) & 1)) continue;
                now.push_back(j);
            }
            for(int x : now) for(int y : now){
                if(x < y && G[x][y]) e--;
                G[x].flip(y);
                if(x > y && G[x][y]) e++;
            }
            V.push_back(now);
            self(self, d + 1);
            V.pop_back();
            for(int x : now) for(int y : now){
                if(x < y && G[x][y]) e--;
                G[x].flip(y);
                if(x > y && G[x][y]) e++;
            }
        }
    };
    dfs(dfs, 0);
    report(ans);
    for(auto _ : RES) invert(_);
    return;
}
