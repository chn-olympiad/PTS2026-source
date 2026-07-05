#include <bits/stdc++.h>
#include "starmap.h"
#define fi first
#define endl '\n'
#define se second
#define il inline
#define pb push_back
#define INF 0x3f3f3f3f
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 0
#else
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
#endif
typedef long long ll;
typedef pair<int, int> pii;
const int N = 5e2 + 10;

void init(int c, int t) { return; }
int _n, G[N][N], K, mi;
vector<int> V, tt;
int calc(vector<int> s)
{
    int res = 0;
    for (auto x : s)
        for (auto y : s)
            res += G[x][y];
    return res / 2;
}
void dfs(int u, int lst)
{
    if (u == K)
    {
        int x = calc(V);
        if (x < mi)
            mi = x, tt = V;
        return;
    }
    for (int i = lst; i <= _n - (K - u) + 1; i++)
        V[u] = i, dfs(u + 1, i + 1);
}
void gogogo(vector<int> s)
{
    for (auto x : s)
        for (auto y : s)
            if (x ^ y)
                G[x][y] ^= 1;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    K = k, _n = n;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            G[i][j] = 0;
    for (int i = 0; i < m; i++)
        G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
    vector<vector<int>> ans;
    while (p--)
    {
        mi = INF;
        V.clear();
        for (int i = 0; i < k; i++) V.pb(0);
        dfs(0, 1);
        if (mi * 2 <= k * (k - 1)) gogogo(tt), ans.pb(tt);
        else break;
    }
    int res = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            res += G[i][j];
    report(res / 2);
    for (auto s : ans) invert(s);
}
