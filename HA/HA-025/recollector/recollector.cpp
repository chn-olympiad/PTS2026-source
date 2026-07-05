// March 7th kawayi desu.

#include <bits/stdc++.h>
using namespace std;

#define int long long
const int N = 5005, mod = 998244353;

int n, u, v, f[N][N], h[N], len[N], th[N], rs[N], tot, siz[N], aoao, ans, inv[N][N], fac[N], ifac[N], mhh[N * 3];
vector<int> g[N];

inline void cadd(int &x, int y)
{
    x = (x + y) % mod;
}

inline int ksm(int x, int y)
{
    int res = 1;
    while(y)
    {
        if(y & 1) res = res * x % mod;
        y >>= 1, x = x * x % mod;
    }
    return res;
}

void recall(int v, int L, int sum)
{
    for(int i = 1; i <= sum; i++) rs[i] = 0;
    // if(len == 1) {h[1] = 1; return;}
    for(int i = 1; i <= sum; i++)
    {
        // 1 <= i - j <= len
        // j >= i - len
        // 1 <= j <= sum - len
        int cr = h[i], vs0 = -1, vs1;
        for(int j = max(1ll, i - L); j <= min(i - 1, sum - L); j++)
        {
            if(!rs[j] && f[v][i - j]) vs0 = j, vs1 = i - j;
            else cadd(cr, -h[j] * f[v][i - j]);
        }
        if(vs0 == -1) continue;
        h[vs0] = cr * inv[v][vs1] % mod;
        rs[vs0] = 1;
    }
    return;
}

void getinv(int u)
{
    vector<pair<int, int> > oaoa;
    for(int j = 1; j <= len[u]; j++)
        if(f[u][j]) oaoa.push_back({j, f[u][j]});
    if(!oaoa.empty())
    {
        int ts = oaoa.size();
        for(int i = 0; i < ts; i++)
            fac[i] = (i == 0 ? 1ll : fac[i - 1]) * oaoa[i].second % mod;
        ifac[ts - 1] = ksm(fac[ts - 1], mod - 2);
        for(int i = ts - 1; i >= 1; i--)
            ifac[i - 1] = ifac[i] * oaoa[i].second % mod;
        for(int i = 0; i < ts; i++) inv[u][oaoa[i].first] = (i == 0 ? 1ll : fac[i - 1]) * ifac[i] % mod;
    }
    return;
}

void dfs(int u, int fa)
{
    len[u] = 1;
    for(auto v : g[u])
        if(v != fa) dfs(v, u), len[u] = max(len[u], len[v] + 1);

    vector<int> vec;
    for(auto v : g[u])
        if(v != fa) vec.push_back(v);
    if(vec.empty()) // leaf
    {
        f[u][1] = 1;
        getinv(u);
        return;
    }
    if(vec.size() == 1)
    {
        for(int i = 1; i <= len[u]; i++) f[u][i] = f[vec[0]][i - 1];
        cadd(ans, -siz[vec[0]]);
        getinv(u);
        return;
    }
    //cout << "solve " << u << ":\n";
    int sum = 0;
    h[0] = 1;
    for(int i = 0; i < vec.size(); i++)
    {
        int v = vec[i];
        for(int j = 0; j <= sum; j++) th[j] = h[j];
        for(int j = 0; j <= sum + len[v]; j++) h[j] = 0;

        for(int j = 1; j <= sum + len[v]; j++)
        for(int k = max(1ll, j - sum); k <= min(len[v], j); k++) // j - k <= sum
            cadd(h[j], th[j - k] * f[v][k] % mod);
        sum += len[v];
    }

    for(int i = 0; i < vec.size(); i++)
    {
        int v = vec[i];
        for(int j = 1; j <= sum; j++) th[j] = h[j];
        recall(v, len[v], sum); sum -= len[v];
        int cv = 0;
        for(int j = 2; j <= len[v] + 1; j++)
        {
            for(int k = 1; k <= sum; k++)
            {
                int tg = h[k] * (j - 1) % mod * f[v][j - 1] % mod * mhh[k + j - 1] % mod;
                cadd(f[u][j], tg);
                cadd(cv, tg);
            }
        }
        cadd(ans, -cv * siz[v] % mod);
        sum += len[v];
        for(int j = 1; j <= sum; j++) h[j] = th[j];
    }
    getinv(u);
    vec.clear();
    return;
}

void dfs1(int u, int fa)
{
    int cs = 0; siz[u] = 1;
    for(auto v : g[u])
        if(v != fa) dfs1(v, u), cs++, siz[u] += siz[v], cadd(aoao, siz[v]);
    if(cs) tot = tot * cs % mod;
    return;
}

void solve()
{
    cin >> n; tot = 1; aoao = 0;
    for(int i = 1; i < n; i++)
    {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dfs1(1, 0);
    ans = aoao % mod;
    dfs(1, 0);
    for(int i = 1; i <= n; i++)
    for(int j = 0; j <= len[i]; j++) f[i][j] = inv[i][j] = 0;
    cout << (ans + mod) % mod << '\n';
    for(int i = 1; i <= n; i++) g[i].clear();
    return;
}

signed main()
{
    ios :: sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    for(int i = 1; i <= 10000; i++) mhh[i] = ksm(i, mod - 2);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, t; cin >> c >> t;
    while(t--) solve();
    return 0;
}

