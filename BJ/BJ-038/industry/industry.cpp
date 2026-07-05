#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <queue>
#include <set>
#include <map>
#include <bitset>
#include <functional>
#include <numeric>
#include <ctime>
#include <chrono>
#include <random>
#include <cassert>

typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double lf;

namespace FastIO
{
    const int MAXSIZE = 1 << 20;
    char buf[MAXSIZE], *p1, *p2;
    #define gc (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, MAXSIZE, stdin), p1 == p2) ? EOF : *p1++)
    template <typename T> inline void read(T &x)
    {
        x = 0; char ch = gc; bool f = 0;
        while (ch < '0' || ch > '9') { if (ch == '-') f = 1; ch = gc; }
        while (ch >= '0' && ch <= '9') x = x * 10 + (ch ^ 48), ch = gc;
        if (f) x = -x;
    }
} using FastIO::read;

using namespace std;

const int MAXN = 1e5 + 10;

int n, q;
vector <int> e[MAXN];

inline ull calch(ull x) { return x * x * x * 572956127 + 127295783; }

namespace Solution1
{
    const int MAXM = 2010;
    int rt; ull h[MAXM][MAXM];
    int dfn[MAXM], idx[MAXM], clk, sz[MAXM], ff[MAXM];
    vector <int> vec[MAXM];
    void dfs(int u, int fa)
    {
        h[rt][u] = 1, ff[u] = fa;
        dfn[u] = ++clk, idx[clk] = u, sz[u] = 1;
        vec[u].clear();
        for (auto v : e[u]) if (v ^ fa) dfs(v, u), h[rt][u] += calch(h[rt][v]), sz[u] += sz[v], vec[u].push_back(v);
    }
    int rk[MAXM][MAXM], tmp[MAXM], pos[MAXM];
    inline bool cmp(int u, int v)
    {
        if (h[rt][u] == h[rt][v]) return 0;
        int lmt = min(vec[u].size(), vec[v].size());
        for (int i = 0; i < lmt; i++)
            if (h[rt][vec[u][i]] != h[rt][vec[v][i]]) return cmp(vec[u][i], vec[v][i]);
        return vec[u].size() > vec[v].size();
    }
    void dfs1(int u, int fa)
    {
        // cout << fa << ' ' << u << '\n';
        for (auto v : e[u]) if (v ^ fa) dfs1(v, u);
        int l = dfn[u] + 1, r = dfn[u];
        for (auto v : e[u]) if (v ^ fa)
        {
            if (l > r) { l = dfn[v], r = dfn[v] + sz[v] - 1; continue; }
            int _l = dfn[v], _r = dfn[v] + sz[v] - 1;
            for (int i = l, j = _l, k = 0; i <= r || j <= _r; )
                if (j > _r || (i <= r && !cmp(rk[rt][j], rk[rt][i]))) tmp[++k] = rk[rt][i++];
                else tmp[++k] = rk[rt][j++];
            for (int i = l; i <= _r; i++) rk[rt][i] = tmp[i - l + 1], pos[rk[rt][i]] = i;
            r = _r;
        }
        rk[rt][dfn[u]] = u, pos[u] = dfn[u];
        sort(vec[u].begin(), vec[u].end(), [&](int x, int y) { return pos[x] < pos[y]; });
    }
    inline void solve()
    {
        for (rt = 1; rt <= n; rt++)
        {
            clk = 0;
            dfs(rt, 0);
            dfs1(rt, 0);
            for (int i = 1; i <= n; i++) tmp[i] = rk[rt][i];
            int sum = 1; rk[rt][tmp[1]] = 1;
            for (int i = 2; i <= n; i++)
            {
                if (cmp(tmp[i - 1], tmp[i])) sum = i;
                rk[rt][tmp[i]] = sum;
            }
            // cout << "\n";
            // for (int i = 1; i <= n; i++) cout << tmp[i] << ' ' << rk[rt][tmp[i]] << '\n';
        }
        // cout << rk[18][7] << '\n';
        
        int s, t, ox, oy, r;
        while (q--)
        {
            read(s), read(t), read(ox), read(oy), read(r);
            cout << (rk[s][t] <= r) << '\n';
            // for (int i = 1; i <= n; i++) cout << rk[s][i] << ' '; cout << '\n';
        }
    }
}

namespace Solution2
{
    int lg[MAXN], dep[MAXN], f[MAXN][20];
    void dfs(int u, int t)
    {
        f[u][0] = t, dep[u] = dep[t] + 1;
        for (int i = 1; i < lg[dep[u]]; i++)
            f[u][i] = f[f[u][i - 1]][i - 1];
        for (auto v : e[u])
            if (v ^ t) dfs(v, u);
    }
    int lca(int u, int v)
    {
        if (dep[u] < dep[v]) swap(u, v);
        while (dep[u] > dep[v]) u = f[u][lg[dep[u] - dep[v]] - 1];
        if (u == v) return u;
        for (int i = lg[dep[u]] - 1; ~i; i--)
            if (f[u][i] ^ f[v][i]) u = f[u][i], v = f[v][i];
        return f[u][0];
    }
    int dist(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
    inline void solve()
    {
        for (int i = 1; i <= n; i++) lg[i] = lg[i >> 1] + 1;
        dfs(1, 0);
        int s, t, ox, oy, r;
        while (q--)
        {
            read(s), read(t), read(ox), read(oy), read(r);
            if (ox == 0 && oy == 0) cout << (s == t) << '\n';
            else if (ox == 0 || oy == 0) cout << 1 << "\n";
            else cout << dist(s, t) + 1 << '\n';
        }
    }
}

int main()
{
    // int start = clock();
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    int cid; read(cid);
    read(n);
    for (int i = 1, u, v; i < n; i++) read(u), read(v), e[u].push_back(v), e[v].push_back(u);
    read(q);
    if (cid == 2) return Solution2::solve(), 0;
    if (cid >= 5 && cid <= 8)
    {
        Solution1::solve();
        return 0;
    }
    Solution1::solve();
    // cerr << 1.0 * (clock() - start) / CLOCKS_PER_SEC << '\n';
    return 0;
}