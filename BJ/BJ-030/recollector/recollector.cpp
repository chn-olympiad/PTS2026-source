#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353;

inline int ksm(int x, int y)
{
    register int ans = 1, res = x;
    while(y)
    {
        if(y & 1)ans = (ans * res) % mod;
        res = (res * res) % mod;
        y >>= 1;
    }
    return ans;
}

int inv[100010];

struct edge
{
    int u, v, nxt;
}e[200010];

int h[100010], cnt;

void addedge(int u, int v)
{
    e[++cnt] = {u, v, h[u]};
    h[u] = cnt;
}

int f[5010][5010], g[5010][5010], h1[5010], h2[5010], w[5010];

int n;

int fa[5010], siz[5010], dep[5010];

void dfs1(int x, int fn)
{
    fa[x] = fn;
    dep[x] = 1;
    siz[x] = 1;
    for(int i = h[x];i;i = e[i].nxt)
    {
        int v = e[i].v;
        if(v == fn)continue;
        dfs1(v, x);
        siz[x] += siz[v];
        dep[x] = max(dep[x], dep[v] + 1);
    }
    return;
}

void dfs2(int x)
{
    for(int i = h[x];i;i = e[i].nxt)
    {
        int v = e[i].v;
        if(v == fa[x])continue;
        dfs2(v);
    }
    siz[x] = dep[x] = 1;
    w[0] = 1;
    int sz = 0;
    for(int o = h[x];o;o = e[o].nxt)
    {
        int v = e[o].v;
        if(v == fa[x])continue;
        for(int i = 0;i <= sz;i++)
        {
            for(int j = 1;j <= dep[v];j++)
            {
                h1[i + j] += w[i] * g[v][j] % mod;
                h1[i + j] %= mod;
            }
        }
        siz[x] += siz[v];
        dep[x] = max(dep[x], dep[v] + 1);
        sz += dep[v];
        for(int i = 0;i <= sz;i++)w[i] = h1[i], h1[i] = 0;
    }
    for(int o = h[x];o;o = e[o].nxt)
    {
        int v = e[o].v;
        if(v == fa[x])continue;
        for(int i = 0;i <= sz;i++)h1[i] = w[i], h2[i] = 0;
        int p = 0;
        while(g[v][p + 1] == 0)p++;
        for(int i = 0;i <= sz - dep[v];i++)
        {
            h2[i] = h1[i + p + 1];
            if(g[v][p + 1] > n)h2[i] = h2[i] * ksm(g[v][p + 1], mod - 2) % mod;
            else h2[i] = (h2[i] * inv[g[v][p + 1]]) % mod;
            for(int j = p + 1;j <= dep[v];j++)
            {
                h1[i + j] = h1[i + j] - h2[i] * g[v][j] % mod + mod;
                if(h1[i + j] >= mod)h1[i + j] -= mod;
            }
        }
        int q = 0;
        while(h2[q] == 0)q++;
        for(int i = 1;i <= dep[v];i++)
        {
            f[x][i] += f[v][i];
            if(f[x][i] >= mod)f[x][i] -= mod;
            for(int s = q;s <= sz - dep[v];s++)
            {
                f[x][i] += (siz[x] - siz[v] - 1) * i * g[v][i] % mod * h2[s] % mod * inv[s + i] % mod;
                g[x][i] += g[v][i] % mod * h2[s] % mod * i % mod * inv[s + i] % mod;
                if(g[x][i] >= mod)g[x][i] -= mod;
                if(f[x][i] >= mod)f[x][i] -= mod;
            }
        }
    }
    for(int i = 0;i <= siz[x];i++)w[i] = h1[i] = h2[i] = 0;
    if(siz[x] == 1)f[x][1] = 0, g[x][1] = 1;
    else
    {
        for(int i = dep[x];i >= 1;i--)f[x][i] = f[x][i - 1], g[x][i] = g[x][i - 1];
    }
    return;
}

signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, T;
    cin >> c >> T;
    while(T--)
    {
        cin >> n;
        inv[0] = 1;
        for(int i = 1;i <= n;i++)inv[i] = ksm(i, mod - 2);
        for(int i = 1;i < n;i++)
        {
            int u, v;
            cin >> u >> v;
            addedge(u, v);
            addedge(v, u);
        }
        dfs1(1, 0);
        dfs2(1);
        int ans = 0;
        for(int i = 0;i <= dep[1];i++)ans += f[1][i], ans %= mod;
        cout << ans << "\n";
        for(int i = 1;i <= n;i++)for(int j = 0;j <= dep[i];j++)f[i][j] = g[i][j] = 0;
        for(int i = 1;i <= n;i++)h[i] = 0;
        for(int i = 1;i <= cnt;i++)e[i] = {0, 0, 0};
        cnt = 0;
    }
    return 0;
}