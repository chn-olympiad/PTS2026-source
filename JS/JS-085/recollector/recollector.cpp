#include <bits/stdc++.h>
using namespace std;
#define getchar() p1 == p2 && (p2 = p1 + fread(buf, 1, 1000000, stdin), p1 == p2) ? EOF : *p1++
char buf[1000000], *p1 = buf, *p2 = buf;
template <typename T>
void read(T &x)
{
    x = 0;
    int f = 1;
    char c = getchar();
    for (; c < '0' || c > '9'; c = getchar())
        if (c == '-')
            f = -f;
    for (; c >= '0' && c <= '9'; c = getchar())
        x = x * 10 + (c ^ '0');
    x *= f;
}
template <typename T, typename... Args>
void read(T &x, Args &...y)
{
    read(x);
    read(y...);
}
using ll = long long;
const int P = 998244353;
int fac[10020];
int ifac[10020];
int inv[10020];
int n;
vector<int> a[5020];
int f[5020][5020];
int g[5020];
int G[5020];
int ans;
int sz[5020];
int len[5020];
int mnlen[5020];
int pre[5020];
int suf[5020][5020];
int add(int x, int y) { return x + y >= P ? x + y - P : x + y; }
void Add(int &x, int y) { x = add(x, y); }
int sub(int x, int y) { return x - y < 0 ? x - y + P : x - y; }
void Sub(int &x, int y) { x = sub(x, y); }
int mul(int x, int y) { return 1LL * x * y % P; }
void Mul(int &x, int y) { x = mul(x, y); }
int qpow(int x, int y)
{
    x %= P;
    int ret = 1;
    for (; y > 0; y >>= 1)
    {
        if (y & 1)
            Mul(ret, x);
        Mul(x, x);
    }
    return ret;
}
void clear()
{
    ans = 0;
    for (int i = 1; i <= n; i++)
        a[i].clear();
    memset(f, 0, sizeof(f));
    memset(g, 0, sizeof(g));
    memset(G, 0, sizeof(G));
    memset(sz, 0, sizeof(sz));
    memset(len, 0, sizeof(len));
    memset(pre, 0, sizeof(pre));
    memset(suf, 0, sizeof(suf));
}
void dfs(int u, int p)
{
    sz[u] = 1;
    len[u] = 1;
    mnlen[u] = n + 1;
    int totlen = 0;
    for (int v : a[u])
    {
        if (v == p)
            continue;
        dfs(v, u);
        sz[u] += sz[v];
        Add(ans, sz[v]);
        len[u] = max(len[u], len[v] + 1);
        mnlen[u] = min(mnlen[u], mnlen[v] + 1);
    }
    if (sz[u] == 1)
    {
        f[u][1] = 1;
        mnlen[u] = 1;
        return;
    }
    // cout << u << ' ' << mnlen[u] << '\n';
    g[0] = 1;
    // cout << u << ": ";
    // for (int i = 0; i <= n; i++)
    //     cout << g[i] << ' ';
    // cout << '\n';
    for (int v : a[u])
    {
        if (v == p)
            continue;
        for (int i = 0; i <= totlen; i++)
            G[i] = 0;
        for (int i = 0; i <= totlen; i++)
        {
            for (int j = 1; j <= len[v]; j++)
                Add(G[i + j], mul(g[i], f[v][j]));
        }
        totlen += len[v];
        for (int i = 0; i <= totlen; i++)
            g[i] = G[i];
        // cout << u << ' ' << v << ' ' << len[v] << '\n';
        // cout << u << ": ";
        // for (int i = 0; i <= n; i++)
        //     cout << g[i] << ' ';
        // cout << '\n';
    }
    // cout << u << ": ";
    // for (int i = 0; i <= n; i++)
    //     cout << g[i] << ' ';
    // cout << '\n';
    // {
    //     int tmp = 0;
    //     pre[0][0] = 1;
    //     for (int k = 0; k < a[u].size(); k++)
    //     {
    //         int v = a[u][k];
    //         if (v == p)
    //         {
    //             for (int i = 0; i <= tmp; i++)
    //                 pre[k + 1][i] = pre[k][i];
    //             continue;
    //         }
    //         for (int i = 0; i <= tmp; i++)
    //         {
    //             for (int j = 1; j <= len[v]; j++)
    //                 Add(pre[k + 1][i + j], mul(pre[k][i], f[v][j]));
    //         }
    //         tmp += len[v];
    //     }
    // }
    {
        int tmp = 0;
        suf[a[u].size()][0] = 1;
        for (int k = (int)a[u].size() - 1; k >= 0; k--)
        {
            int v = a[u][k];
            if (v == p)
            {
                for (int i = 0; i <= tmp; i++)
                    suf[k][i] = suf[k + 1][i];
                continue;
            }
            for (int i = 0; i <= tmp; i++)
            {
                for (int j = 1; j <= len[v]; j++)
                    Add(suf[k][i + j], mul(suf[k + 1][i], f[v][j]));
            }
            tmp += len[v];
        }
    }
    int totpre = 0;
    int totsuf = totlen;
    int totpremn = 0;
    int totsufmn = 0;
    for (int v : a[u])
    {
        if (v == p)
            continue;
        totsufmn += mnlen[v];
    }
    pre[0] = 1;
    for (int k = 0; k < a[u].size(); k++)
    {
        int v = a[u][k];
        if (v == p)
            continue;
        totsuf -= len[v];
        totsufmn -= mnlen[v];
        for (int i = 0; i <= totlen - len[v]; i++)
            g[i] = 0;
        for (int i = totpremn; i <= totpre; i++)
        {
            for (int j = totsufmn; j <= totsuf; j++)
                Add(g[i + j], mul(pre[i], suf[k + 1][j]));
        }
        // for (int i = 0; i <= totlen - len[v]; i++)
        // {
        //     for (int j = 1; j <= len[v]; j++)
        //         Add(g[i], mul(g[i + j], f[v][j]));
        // }
        // for (int i = 0; i <= totlen; i++)
        //     g[i] = G[i];
        // cout << u << " del " << v << ": ";
        // for (int i = 0; i <= n; i++)
        //     cout << g[i] << ' ';
        // cout << '\n';
        for (int i = 0; i <= totlen - len[v]; i++)
        {
            for (int j = 1; j <= len[v]; j++)
            {
                // if (f[v][j] && g[i])
                //     cout << u << ' ' << v << ' ' << i << ' ' << j << ' ' << sz[v] << ' ' << f[v][j] << ' ' << g[i] << ' ' << inv[i + j] << '\n';
                int choose_j = mul(j, mul(f[v][j], mul(g[i], inv[i + j])));
                Add(f[u][j + 1], choose_j);
                // if (f[v][j] && g[i])
                //     cout << mul(sz[v], choose_j) << '\n';
                Sub(ans, mul(sz[v], choose_j));
            }
        }
        // for (int i = 0; i <= totlen; i++)
        //     G[i] = 0;
        // for (int i = 0; i <= totlen - len[v]; i++)
        // {
        //     for (int j = 1; j <= len[v]; j++)
        //         Add(G[i + j], mul(g[i], f[v][j]));
        // }
        // for (int i = 0; i <= totlen; i++)
        //     g[i] = G[i];
        for (int i = 0; i <= totpre + len[v]; i++)
            G[i] = 0;
        for (int i = 0; i <= totpre; i++)
        {
            for (int j = 1; j <= len[v]; j++)
                Add(G[i + j], mul(pre[i], f[v][j]));
        }
        totpre += len[v];
        for (int i = 0; i <= totpre; i++)
            pre[i] = G[i];
        totpremn += mnlen[v];
    }
    // cout << u << ": ";
    // for (int j = 1; j <= len[u]; j++)
    // {
    //     cout << f[u][j] << ' ';
    //     // for (int v : a[u])
    //     // {
    //     //     if (v == p)
    //     //         continue;
    //     //     Sub(ans, mul(f[v][j - 1], sz[v]));
    //     // }
    // }
    // cout << '\n';
    for (int i = 0; i <= totlen; i++)
        g[i] = G[i] = pre[i] = 0;
    // {
    //     int tmp = 0;
    //     pre[0][0] = 0;
    //     for (int k = 0; k < a[u].size(); k++)
    //     {
    //         int v = a[u][k];
    //         if (v == p)
    //         {
    //             for (int i = 0; i <= tmp; i++)
    //                 pre[k + 1][i] = 0;
    //             continue;
    //         }
    //         for (int i = 0; i <= tmp + len[v]; i++)
    //             pre[k + 1][i] = 0;
    //         tmp += len[v];
    //     }
    // }
    {
        int tmp = 0;
        suf[a[u].size()][0] = 0;
        for (int k = (int)a[u].size() - 1; k >= 0; k--)
        {
            int v = a[u][k];
            if (v == p)
            {
                for (int i = 0; i <= tmp; i++)
                    suf[k][i] = 0;
                continue;
            }
            for (int i = 0; i <= tmp + len[v]; i++)
                suf[k][i] = 0;
            tmp += len[v];
        }
    }
}
void solve()
{
    read(n);
    for (int i = 1; i < n; i++)
    {
        int u, v;
        read(u, v);
        a[u].emplace_back(v);
        a[v].emplace_back(u);
    }
    dfs(1, 0);
    cout << ans << '\n';
    clear();
}
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    fac[0] = 1;
    for (int i = 1; i <= 10000; i++)
        fac[i] = mul(fac[i - 1], i);
    ifac[10000] = qpow(fac[10000], P - 2);
    for (int i = 10000; i >= 1; i--)
        ifac[i - 1] = mul(ifac[i], i);
    for (int i = 1; i <= 10000; i++)
        inv[i] = mul(fac[i - 1], ifac[i]);
    int c, t;
    read(c, t);
    while (t--)
        solve();
    return 0;
}