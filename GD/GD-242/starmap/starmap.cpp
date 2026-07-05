#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

bool St;

void init(int c, int t){}
int N;
vector<pair<int, int>> eg; map<int, int> f; map<int, pair<int, int>> pr; vector<pair<int, int>> kk;
int dfs(int S){
    if (f.count(S)) return f[S]; int mxn(__builtin_popcount(S));
    for (auto [x, y]: kk) if (__builtin_popcount(S ^ y) > mxn) pr[S] = {x, S^y}, mxn = max(mxn, dfs(S^y));
    return f[S] = mxn;
}
void dfs2(int S){
    if (!pr.count(S)) return; auto [x, y] = pr[S]; vector<int> res;
    for (int i(0); i<N; ++i) if (x>>i&1) res.push_back(i+1); invert(res); dfs2(y);
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
    if (n > 8){report(n*(n-1)/2); return;} N = n; eg.clear(); f.clear(); pr.clear(); kk.clear();
    for (int i(1); i<=n; ++i) for (int j(i+1); j<=n; ++j) eg.push_back({i, j});
    int S(0); for (int i(0); i<m; ++i) S |= 1<<(find(eg.begin(), eg.end(), pair<int, int>{u[i], v[i]})-eg.begin());
    for (int i(0); i<(1<<n); ++i) if (__builtin_popcount(i) == k){
        vector<int> vec; for (int j(0); j<n; ++j) if (i>>j&1) vec.push_back(j+1); int S(0);
        for (auto a: vec) for (auto b: vec) if (a < b){
            S |= 1<<(find(eg.begin(), eg.end(), pair<int, int>{a, b})-eg.begin());
        }
        kk.push_back({i, S});
    }
    report(dfs(S)); dfs2(S);
}

bool Ed;
