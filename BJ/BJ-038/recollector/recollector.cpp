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

const int MAXN = 5010, mod = 998244353;

ll inv[MAXN << 1];
inline ll qpow(ll x, ll y = mod - 2) { ll res = 1; while (y) y & 1 && (res = res * x % mod), x = x * x % mod, y >>= 1; return res; }

int n; ll ans;
vector <int> e[MAXN];

int sz[MAXN], f[MAXN][MAXN], g[MAXN], h[MAXN];
void dfs(int u, int fa)
{
    sz[u] = 1;
    for (auto v : e[u]) if (v ^ fa) dfs(v, u), sz[u] += sz[v];
    g[0] = 1; for (int i = 1; i <= sz[u]; i++) g[i] = 0;
    int t = 0, cnt = 0;
    for (auto v : e[u]) if (v ^ fa)
    {
        for (int i = t; i >= 0; i--)
        {
            for (int j = sz[v]; j >= 1; j--)
                g[i + j] = (g[i + j] + (ll)f[v][j] * g[i]) % mod;
            g[i] = (ll)g[i] * f[v][0] % mod;
        }
        t += sz[v], cnt++;
    }
    for (int i = 0; i <= sz[u]; i++) f[u][i] = 0;
    if (!cnt)
    {
        f[u][0] = 1;
        return;
    }
    for (auto v : e[u]) if (v ^ fa)
    {
        t -= sz[v];
        int p = 0; while (p <= sz[v] && !f[v][p]) p++;
        ll mul = qpow(f[v][p]);
        for (int i = 0; i <= t; i++)
        {
            h[i] = g[i + p];
            for (int j = p + 1; j <= sz[v] && j <= i + p; j++)
                h[i] = (h[i] - (ll)h[i + p - j] * f[v][j]) % mod;
            h[i] = (ll)h[i] * mul % mod;
        }
        for (int i = 0; i <= t; i++)
            for (int j = 0; j <= sz[v]; j++)
            {
                ll cur = (ll)f[v][j] * h[i] % mod * (j + 1) % mod * inv[i + j + cnt] % mod;
                // cout << v << ' ' << i << ' ' << j << ' ' << cur << ' ' << sz[v] << '\n';
                ans = (ans + cur * (sz[u] - sz[v] - 1)) % mod;
                f[u][j + 1] = (f[u][j + 1] + cur) % mod;
            }
        t += sz[v];
    }
    // cout << u << "\n";
    // for (int i = 0; i <= sz[u]; i++) cout << f[u][i] << ' '; cout << '\n';
}

int main()
{
    // int start = clock();
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    inv[0] = inv[1] = 1;
    for (int i = 2; i < MAXN << 1; i++) inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    int cid, T; read(cid), read(T);
    while (T--)
    {
        read(n);
        for (int i = 1; i <= n; i++) e[i].clear();
        for (int i = 1, u, v; i < n; i++) read(u), read(v), e[u].push_back(v), e[v].push_back(u);
        ans = 0, dfs(1, 0);
        cout << (ans < 0 ? ans + mod : ans) << '\n';
    }
    // cerr << 1.0 * (clock() - start) / CLOCKS_PER_SEC << '\n';
    return 0;
}