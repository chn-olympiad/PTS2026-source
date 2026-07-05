#include <bits/stdc++.h>
using namespace std;

const int N = 5005;
typedef long long ll;
const ll mod = 998244353;
const ll G = 3;

struct Link
{
    int v, next;
} graph[N << 1];
int nume, head[N];
inline void addLink(int u, int v)
{
    graph[++nume] = {v, head[u]};
    head[u] = nume;
}

inline ll ksm(ll a, ll k = mod - 2)
{
    ll res = 1;
    while (k)
    {
        if (k & 1) res = res * a % mod;
        a = a * a % mod; k >>= 1;
    }
    return res;
}

int sub, T;
int n, u, v;
int siz[N], dep;

ll inv[N << 1];
ll f[N][N], g[N][N], h[N][2], dp[N][N], ans;

void dfs1(int u, int fa)
{
    bool leaf = true;
    int v, cnt = 0; 
    for (int ei = head[u]; ei; ei = graph[ei].next)
    {
        v = graph[ei].v;
        if (v == fa) continue;
        leaf = false;
        dfs1(v, u);
        cnt += siz[v];
    }
    if (leaf)
    {
        siz[u] = 1;
        f[u][1] = 1;
        return;
    }
    ll tmp;
    for (int ei = head[u]; ei; ei = graph[ei].next)
    {
        v = graph[ei].v;
        if (v == fa) continue;

        g[u][0] = 1;
        for (int i = 1; i <= cnt - siz[v]; ++i)
            g[u][i] = 0;
        siz[u] = 0;
        for (int ej = head[u], w; ej; ej = graph[ej].next)
        {
            w = graph[ej].v;
            if (w == fa || w == v) continue;
            // NTT is correct, but i forgot it. I'm gonna cry.
            for (int i = siz[u]; i >= 0; --i)
            {
                for (int j = siz[w]; j >= 1; --j)
                    g[u][i + j] = (g[u][i + j] + g[u][i] * f[w][j] % mod) % mod;
                g[u][i] = 0;
            }
            siz[u] += siz[w];
        }
        
        for (int i = 0; i <= siz[u]; ++i)
        {
            for (int j = 1; j <= siz[v]; ++j)
            {
                tmp = g[u][i] * f[v][j] % mod * inv[i + j] % mod;
                f[u][j + 1] = (f[u][j + 1] + tmp * j % mod) % mod;
                h[v][0] = (h[v][0] + tmp * j % mod) % mod;
                h[v][1] = (h[v][1] + tmp * i % mod) % mod;
            }
        }
    }
    siz[u] = cnt + 1;
    for (int i = 1; i <= siz[u]; ++i)
    {
        f[u][i] %= mod;
    }
}

void dfs2(int u, int fa)
{
    int v; 
    h[u][0] %= mod, h[u][1] %= mod;
    if (fa) dp[u][0] = dp[fa][0] * h[u][0] % mod;
    else dp[u][0] = 1;
    for (int i = 1; i <= dep; ++i)
    {
        dp[u][i] += dp[fa][i] * h[u][0] % mod;
        dp[u][i] += dp[fa][i - 1] * h[u][1] % mod;
        dp[u][i] %= mod;
        ans = (ans + dp[u][i] * i % mod) % mod;
    }
    for (int ei = head[u]; ei; ei = graph[ei].next)
    {
        v = graph[ei].v;
        if (v == fa) continue;
        ++dep;
        dfs2(v, u);
        --dep;
    }
}

inline void solve()
{
    nume = ans = 0;
    memset(f, 0, sizeof f);
    memset(dp, 0, sizeof dp);

    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        head[i] = h[i][0] = h[i][1] = 0;
    }
    for (int i = 1; i < n; ++i)
    {
        scanf("%d%d", &u, &v);
        addLink(u, v);
        addLink(v, u);
    }

    dfs1(1, 0);

    dfs2(1, 0);

    printf("%lld\n", ans);
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    inv[1] = 1;
    for (int i = 2; i < N << 1; ++i)
    {
        inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    }
    scanf("%d%d", &sub, &T);
    while (T--) solve();
    return 0;
}