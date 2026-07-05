#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define P emplace_back
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
#define pii pair<int, int>
#define fi first
#define se second
#define all(a) a.begin(), a.end()
#define CLEAR(a, v) memset(a, v, sizeof(a))
#define pc __builtin_popcount
void init(int c, int t) {}
const int N = 505, K = 155; 
int n, m, k, lim, deg[N], g[N][N];
void starmap(int nn, int mm, int kk, int pp, std::vector<int> uu, std::vector<int> vv) {
    n = nn, m = mm, k = kk, lim = pp; rep(i, 1, n) rep(j, 1, n) g[i][j] = (i != j);
    rep(i, 0, m - 1) g[uu[i]][vv[i]] = g[vv[i]][uu[i]] = 0;
    int s = 0; rep(i, 1, n) {deg[i] = 0; rep(j, 1, n) deg[i] += g[i][j]; s += deg[i] % 2;}
    if(k == 2) {
        report(n * (n - 1) / 2);
        rep(i, 1, n) rep(j, i + 1, n) if(g[i][j]) invert(vector<int>{i, j});
        return;
    }
    if(k == 3) {
        report((n * (n - 1) - s) / 2);
        rep(i, 2, n) rep(j, i + 1, n) if(g[i][j]) 
            invert(vector<int>{1, i, j}), g[1][i] ^= 1, g[1][j] ^= 1;
        vector<int> res; rep(i, 2, n) if(g[1][i]) res.P(i);
        for(int i = 0; i + 1 < res.size(); i += 2) invert(vector<int>{1, res[i], res[i + 1]});
        return;
    }
}