#include<bits/stdc++.h>
#define mod 998244353
#define M 5005
using namespace std;
/*
int T(int n)
{
    if(n <= 1) return 1;
    return T(n / 2) + n * n / 4;
}*/
int n, ans, sz[M], dp[M][M], f[M], g[M], tot, inv[M], gg[M][M], TOT[M];
int qpow(int x, int ti)
{
    int ret = 1;
    while(ti)
    {
        if(ti & 1) ret = 1ll * ret * x % mod;
        x = 1ll * x * x % mod;
        ti >>= 1;
    }
    return ret;
}
void init()
{
    for(int i = 0; i < M; i++) inv[i] = qpow(i, mod - 2);
}
vector<int> v[M];
void add(int &x, int y)
{
    x += y;
    if(x >= mod) x -= mod;
}
void ins(int x)
{
    for(int i = 0; i <= tot + sz[x]; i++) g[i] = 0;
    for(int i = 0; i <= tot; i++) for(int j = 0; j <= sz[x]; j++) add(g[i + j], 1ll * f[i] * dp[x][j] % mod);
    tot += sz[x];
    for(int i = 0; i <= tot; i++) f[i] = g[i];
}
/*
void del(int x)
{
    for(int i = 0; i <= tot - sz[x]; i++) g[i] = 0;
    for(int i = 1; i <= tot; i++)
    {
        g[i - 1] = f[i] * qpow()
    }
    //for(int i = tot; i >= 0; i--) for(int j = 0; j <= sz[x] && j <= i; j++) add(f[i], mod - 1ll * f[i - j] * dp[x][j] % mod);
    tot -= sz[x];
}*/
void clr()
{
    tot = 0;
    f[0] = 1;
}
void dfs(int x, int ft)
{
    sz[x] = 1;
    for(auto t : v[x]) if(t != ft) dfs(t, x);
    vector<int> nv;
    for(auto t : v[x]) if(t != ft) nv.push_back(t);
    v[x] = nv;
    if(!v[x].size())
    {
        dp[x][0] = 0;
        dp[x][1] = 1;
        return;
    }
    sort(v[x].begin(), v[x].end(), [&](int a, int b){
        if(sz[a] != sz[b]) return sz[a] < sz[b];
        return a < b;
    });
    TOT[v[x].size()] = 0;
    gg[v[x].size()][0] = 1;
    for(int id = v[x].size() - 1; id > 0; id--)
    {
        int tt = v[x][id];
        for(int i = 0; i <= TOT[id + 1] + sz[tt]; i++) gg[id][i] = 0;
        for(int i = 0; i <= TOT[id + 1]; i++) for(int j = 0; j <= sz[tt]; j++) add(gg[id][i + j], 1ll * gg[id + 1][i] * dp[tt][j] % mod);
        TOT[id] = TOT[id + 1] + sz[tt];
    }
    int all = 0;
    for(auto t : v[x]) all += sz[t];
    for(int i = 0; i < v[x].size() - 1; i++)
    {
        for(int j = 0; j <= tot + TOT[i + 1]; j++) g[j] = 0;
        for(int j = 0; j <= tot; j++) for(int k = 0; k <= TOT[i + 1]; k++) add(g[j + k], 1ll * f[j] * gg[i + 1][k] % mod);
        int tt = v[x][i];
        for(int j = 0; j <= sz[tt]; j++) if(dp[tt][j]) for(int k = 0; k <= tot + TOT[i + 1]; k++) if(g[k])
        {
            int w = 1ll * dp[tt][j] * g[k] % mod * j % mod * inv[k + j] % mod;
            add(dp[x][j + 1], w);
            add(ans, 1ll * w * (all - sz[tt]) % mod);
        }
        ins(v[x][i]);
    }
    auto upd = [&](int tt)
    {
        for(int i = 0; i <= sz[tt]; i++) if(dp[tt][i]) for(int j = 0; j <= tot; j++) if(f[j])
        {
            int w = 1ll * dp[tt][i] * f[j] % mod * i % mod * inv[i + j] % mod;
            add(dp[x][i + 1], w);
            add(ans, 1ll * w * (all - sz[tt]) % mod);
        }
        ins(tt);
    };
    upd(v[x].back());
    clr();
    /*
    if(x == 2)
    {
        cout << tot << '\n';
        for(int i = 0; i <= tot; i++) cout << f[i] << ' ';
        cout << '\n';
    }
    for(int i = 0; i < v[x].size() - 1; i++)
    {
        del(v[x][i]);
        if(x == 2)
        {
            cout << tot << '\n';
            for(int i = 0; i <= tot; i++) cout << f[i] << ' ';
            cout << '\n';
        }
        upd(v[x][i]);
    }*/
    for(auto t : v[x]) sz[x] += sz[t];
    //cout << x << ' ' << sz[x] << ' ' << ans << '\n';
    //for(int i = 0; i <= sz[x]; i++) cout << dp[x][i] << ' ';
    //cout << '\n';
    //clr();
}
void solve()
{
    cin >> n;
    for(int i = 1; i <= n; i++) v[i].clear();
    ans = 0;
    for(int i = 1, x, y; i < n; i++) cin >> x >> y, v[x].push_back(y), v[y].push_back(x);
    clr();
    dfs(1, 0);
    cout << ans << '\n';
    for(int i = 1; i <= n; i++) for(int j = 0; j <= sz[i]; j++) dp[i][j] = 0;
}
signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    init();
    int c, T;
    cin >> c >> T;
    while(T--) solve();
    //cout << T(5000) << '\n';
    return 0;
}
