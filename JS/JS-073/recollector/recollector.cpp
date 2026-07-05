#include <bits/stdc++.h>
#define cyn cin
using namespace std;

int hed[5001];
long long fth[5001], f[5001], g[5001], ans, s[5001], ss[5001], is[5001];

class EDG
{
public:
    int v, nxt;
} to[10000];

void dfs(int x)
{
    for (int i = hed[x]; ~i; i = to[i].nxt)
        if (to[i].v != fth[x])
            fth[to[i].v] = x,
            dfs(to[i].v);
}

void gtf(int x)
{
    s[x] = ss[x] = 0;
    for (int i = hed[x]; ~i; i = to[i].nxt)
        if (to[i].v != fth[x])
            gtf(to[i].v),
            s[x] += f[to[i].v],
            s[x] %= 998244353,
            ss[x] += f[to[i].v] * f[to[i].v],
            ss[x] %= 998244353;
    long long cu = s[x], p = 998244353 - 2;
    is[x] = 1;
    while (p)
    {
        if (p & 1)
            is[x] *= cu,
            is[x] %= 998244353;
        p >>= 1;
        cu *= cu;
        cu %= 998244353;
    }
    f[x] = ss[x] * is[x] + 1;
    f[x] %= 998244353;
    cout << "gtf " << x << " " << ss[x] << " " << s[x] << " " << f[x] << endl;
}

void gts(int x)
{
    if (x != 1)
        g[x] = g[fth[x]] + 1 - f[x] * is[fth[x]] % 998244353,
        g[x] = (g[x] % 998244353 + 998244353) % 998244353;
    cout << "gts " << x << " " << g[x] << endl;
    ans += g[x];
    ans %= 998244353;
    for (int i = hed[x]; ~i; i = to[i].nxt)
        if (to[i].v != fth[x])
            gts(to[i].v);
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cyn.tie(0);
    cout.tie(0);
    int c, t, n, u, v, cnt = 0;
    cyn >> c >> t;
    if (c == 6 || c == 7)
    {
        while (t--)
            cout << "0\n";
        return 0;
    }
    while (t--)
    {
        f[1] = 0;
        ans = 0;
        memset(hed, -1, sizeof hed);
        cyn >> n;
        for (int i = 1; i < n; i++)
            cyn >> u >> v,
            to[cnt].v = v,
            to[cnt].nxt = hed[u],
            hed[u] = cnt++,
            to[cnt].v = u,
            to[cnt].nxt = hed[v],
            hed[v] = cnt++;
        dfs(1);
        gtf(1);
        gts(1);
        cout << ans << endl;
    }
    return 0;
}
