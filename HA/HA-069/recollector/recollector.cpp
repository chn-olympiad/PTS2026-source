#include <bits/stdc++.h>

using namespace std;

#define int long long

#define log(...) fprintf(stderr, __VA_ARGS__)

const int N = 5e3 + 10, MOD = 998244353;

int n, sz[N], fa[N], p[N], f[N][N], cnt[N], tmp[N << 1], inv[N], tmp2[N], tres[N];
vector<int> adj[N];

int qpow(int b, int e)
{
    int res = 1;
    while (e)
    {
        if (e & 1) (res *= b) %= MOD;
        (b *= b) %= MOD, e >>= 1;
    }
    return res;
}

void pre()
{
    for (int i = 1; i < N; i++) inv[i] = qpow(i, MOD - 2);
}

void dfs1(int x)
{
    for (int y : adj[x])
    {
        if (y == fa[x]) continue;
        fa[y] = x; dfs1(y);
    }
}
int pc;
void dfs2(int x)
{
    sz[x] = 1, f[x][0] = 1, cnt[x] = 0;
    if (x != 1 && adj[x].size() == 1)
    {
        f[x][0] = 0, f[x][1] = 1;
        return;
    }
    for (int y : adj[x])
    {
        if (y == fa[x]) continue;
        dfs2(y);
        int r = sz[y]; while (r > 0 && !f[y][r]) r--;
        for (int a = 0; a <= cnt[x]; a++)
            for (int b = 1; b <= r; b++)
                (tmp[a + b] += f[x][a] * f[y][b]) %= MOD;
        cnt[x] += r;
        sz[x] += sz[y];
        for (int a = 0; a <= cnt[x]; a++) f[x][a] = tmp[a], tmp[a] = 0;
    }
    for (int a = 0; a <= sz[x]; a++) tmp2[a] = 0;
    for (int y : adj[x])
    {
        if (y == fa[x]) continue;
        for (int a = 0; a <= cnt[x]; a++) tmp[a] = f[x][a];
        int r = sz[y]; while (r > 0 && !f[y][r]) r--;
        int it = qpow(f[y][r], MOD - 2);
        for (int a = cnt[x]; a >= r; a--)
        {
            tres[a - r] = tmp[a] * it % MOD;
            for (int b = 0; b <= r; b++)
                (tmp[a - b] -= f[y][r - b] * tres[a - r]) %= MOD, pc++;
        }
        for (int s = 1; s <= r; s++)
            for (int t = 0; t <= cnt[x] - r; t++)
            {
                int res = f[y][s] * tres[t] % MOD * s % MOD * inv[s + t] % MOD;
                (tmp2[s + 1] += res) %= MOD, (p[y] += res) %= MOD, pc++;
            }
    }
    for (int a = 0; a <= sz[x]; a++) f[x][a] = tmp2[a], tmp2[a] = 0;
}

void solve()
{
    cin >> n;
    for (int i = 1; i <= n; i++) cnt[i] = 0, fa[i] = p[i] = 0, adj[i].clear(), sz[i] = 0, memset(f[i], 0, sizeof f[i]);
    for (int i = 1, u, v; i <= n - 1; i++) cin >> u >> v, adj[u].push_back(v), adj[v].push_back(u);
    dfs1(1), dfs2(1);
    // for (int i = 2; i <= n; i++) log("p(%lld) = %lld\n", i, p[i]);
    int res = 0;
    for (int i = 2; i <= n; i++) (res += (1 - p[i]) * sz[i]) %= MOD;
    cout << (res + MOD) % MOD << '\n';
    // cerr << "**" << pc << endl;
}

signed main()
{
    pre();
    int c, t; cin >> c >> t;
    while (t--) solve();
}
