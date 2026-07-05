#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {}

const int N = 510;

int n, m, k;
int ma;
vector<int> tmp, tma;
vector<vector<int> > ans;
bool G[N][N];

void dfs(int x, int lev, int tt) {
    if(x > k) {
        if(ma < tt) ma = tt, tma = tmp;
        return;
    }
    for(int i = lev; i <= n - k + x; i++) {
        int tt_ = tt;
        for(int j : tmp) tt_ += (G[i][j] ? -1 : 1);
        tmp.push_back(i);
        dfs(x + 1, i + 1, tt_);
        tmp.pop_back();
    }
}

void starmap(int nn, int mm, int kk, int p, vector<int> u, vector<int> v) {
    n = nn, m = mm, k = kk;
    memset(G, 0, sizeof G);
    ans.clear();
    for(int i = 0; i < u.size(); i++) G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
    for(int i = 1; i <= p; i++) {
        tmp.clear(), tma.clear();
        ma = -1e9, dfs(1, 1, 0);
        if(ma <= 0) break;
        for(int x : tma) for(int y : tma) if(x != y) G[x][y] ^= 1;
        ans.push_back(tma), m += ma;
    }
    report(m);
    for(auto x : ans) invert(x);
}