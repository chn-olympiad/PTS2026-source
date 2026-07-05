#include <bits/stdc++.h>
#include "starmap.h"
typedef unsigned long long ull;
const int N = 3010, P = 31;
int e[N][N], ans;
std::vector <int> X[(1 << 18) + 10];
int stk[N], Ans[N], tans, tx, cid, n, m, k, p;
ull hash (int k) {
    ull ans = 0;
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            ans = ans * P + e[i][j];
    return ans;
}
int at (int s, int i) { return (s >> i - 1) & 1; }
int count (int x) {
    int ans = 0;
    for (int i = 1; i <= n; i++)
        ans += at (x, i);
    return ans;
}
std::unordered_map <ull, int> mp;
void dfs (int step) {
    if (mp[hash (step)] || step > p || step > tx) return ;
    mp[hash (step)] = 1;
    int cnt = 0;
    for (int i = 1; i <= n; i++) 
        for (int j = i + 1; j <= n; j++) 
            cnt += e[i][j];
    if (cnt > ans) {
        tans = step;
        for (int i = 1; i <= step; i++) Ans[i] = stk[i];
        ans = cnt;
    }
    for (int i = 1; i <= tx; i++) {
        stk[step + 1] = i;
        for (int u = 0; u < X[i].size (); u++) {
            for (int v = u + 1; v < X[i].size (); v++) {
                e[X[i][u]][X[i][v]] ^= 1;
            }
        }
        dfs (step + 1);
        for (int u = 0; u < X[i].size (); u++) {
            for (int v = u + 1; v < X[i].size (); v++) {
                e[X[i][u]][X[i][v]] ^= 1;
            }
        }
    }
}
void init (int c, int t) { cid = c; }
void starmap(int a, int b, int c, int d, std::vector<int> u, std::vector<int> v) {
    n = a, m = b, k = c, p = d;
    ans = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            e[i][j] = 0;
    for (int i = 0; i < m; i++) {
        if (u[i] > v[i]) std::swap (u[i], v[i]);
        e[u[i]][v[i]] = 1;
    }
    tx = 0;
    for (int s = 0; s < (1 << n); s++) {
        if (count (s) != k) continue;
        X[++tx].clear ();
        for (int i = 1; i <= n; i++)
            if (at (s, i))
                X[tx].push_back (i);
    }
    dfs (0);
    report (ans);
    for (int i = 1; i <= tans; i++)
        invert (X[Ans[i]]);        
}