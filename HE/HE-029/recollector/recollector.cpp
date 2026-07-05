#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>

using namespace std;

const int N = 5010, mod = 998244353;

#define int long long

#define emp emplace_back

int inv[N];

vector <int> G[N];
int dp[N][N], f[N][N], tmp[N], siz[N], t[N][N], id[N], n, g[N][N];
int ans = 0;

int qpow(int x, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1) res = res * x % mod;
        x = x * x % mod;
        b >>= 1;
    }
    return res;
}

int rev[N];
void NTT(int *f, int k, int op = 0)
{
    for (int i = 1; i < k; i++) rev[i] = (rev[i >> 1] >> 1) | ((i & 1) ? (k >> 1) : 0);
    for (int i = 0; i < k; i++) if (rev[i] < i) swap(f[rev[i]], f[i]);
    for (int len = 2; len <= k; len <<= 1)
    {
        int wn = qpow(3, (mod - 1) / len);
        for (int l = 0, mid = len / 2 - 1; mid + len / 2 < k; l += len, mid += len)
        {
            for (int i = l, w = 1; i <= mid; i++, w = w * wn % mod)
            {
                int x = f[i], y = f[i + len / 2] * w % mod;
                f[i] = x + y;
                f[i + len / 2] = x + mod - y;
                if (f[i] > mod) f[i] -= mod;
                if (f[i + len / 2] > mod) f[i + len / 2] -= mod;
            }
        }
    }
    if (op)
    {
        reverse(f + 1, f + k);
        int inv = qpow(k, mod - 2);
        for (int i = 0; i < k; i++) f[i] = f[i] * inv % mod;
    }
}

int h[N], tmpf[N], tmpg[N];
void Mul(int *f, int *g, int n, int m, int len)
{
    int l = 1;
    while (l <= len) l <<= 1;
    for (int i = 0; i <= n; i++) tmpf[i] = f[i];
    for (int i = n + 1; i < l; i++) tmpf[i] = 0;
    for (int i = 0; i <= m; i++) tmpg[i] = g[i];
    for (int i = m + 1; i < l; i++) tmpg[i] = 0;
    NTT(tmpf, l, 0);
    NTT(tmpg, l, 0);
    for (int i = 0; i < l; i++) h[i] = tmpf[i] * tmpg[i] % mod;
    NTT(h, l, 1);
    for (int i = len + 1; i < l; i++) h[i] = 0;
}
int sd, _s1[N], _s2[N];
void dfs(int x, int fa)
{
    for (auto to : G[x]) if (to != fa) dfs(to, x);
    int tot = 0;
    siz[x] = 1;
    f[x][0] = t[0][0] = 1;
    for (auto to : G[x])
    {
        if (to == fa) continue;
        id[to] = ++tot;
        for (int i = 0; i <= siz[x]; i++) tmp[i] = f[x][i], f[x][i] = 0;
        for (int i = 0; i <= siz[x] + siz[to]; i++) f[x][i] = 0;
        for (int i = 0; i <= siz[x]; i++)
        {
            if (!tmp[i]) continue;
            for (int j = 0; j <= siz[to]; j++)
            {
                if (!dp[to][j]) continue;
                f[x][i + j] += dp[to][j] * tmp[i] % mod;
                ++sd;
            }
        }
        siz[x] += siz[to];
        for (int i = 0; i <= siz[x]; i++) f[x][i] %= mod, t[tot][i] = f[x][i];
        _s1[tot] = siz[x];
    }
    if (!tot) dp[x][1] = 1;
    g[tot + 1][0] = 1, f[x][0] = 1, siz[x] = 1;
    reverse(G[x].begin(), G[x].end());
    for (auto to : G[x])
    {
        if (to == fa) continue;
        tot = id[to];
        for (int i = 0; i <= siz[x]; i++) tmp[i] = f[x][i], f[x][i] = 0;
        for (int i = 0; i <= siz[x] + siz[to]; i++) f[x][i] = 0;
        for (int i = 0; i <= siz[x]; i++)
        {
            if (!tmp[i]) continue;
            for (int j = 0; j <= siz[to]; j++)
            {
                if (!dp[to][j]) continue;
                f[x][i + j] += dp[to][j] * tmp[i] % mod;
                ++sd;
            }
        }
        siz[x] += siz[to];
        for (int i = 0; i <= siz[x]; i++) f[x][i] %= mod, g[tot][i] = f[x][i];
        _s2[tot] = siz[x];
    }
    for (auto to : G[x])
    {
        if (to == fa) continue;
        for (int k = 0; k <= siz[to]; k++) dp[to][k] = dp[to][k] * k % mod, ++sd;
        for (int k = 0; k <= siz[x]; k++) tmp[k] = 0, ++sd;
        tot = id[to];
        // Mul(t[tot - 1], g[tot + 1], siz[x], siz[x], siz[x]);
        for (int i = 0; i <= _s1[tot - 1]; i++)
        {
            if (!t[tot - 1][i]) continue;
            for (int j = 0; j <= _s2[tot + 1]; j++)
            {
                ++sd;
                if (!g[tot + 1][j]) continue;
                tmp[i + j] += t[tot - 1][i] * g[tot + 1][j];
                tmp[i + j] %= mod;
            }
        }
        // for (int i = 0; i <= siz[x]; i++) tmp[i] = h[i];
        // Mul(tmp, dp[to], siz[x], siz[x], siz[x]);
        for (int i = 0; i <= siz[x]; i++)
        {
            ++sd;
            if (!tmp[i]) continue;
            int qw = min(siz[to], siz[x] - i), w = tmp[i], _w = w * (siz[x] - siz[to] - 1) % mod;
            for (int k = 0, g = 0; k <= qw; k++)
            {
                ++sd;
                if (!dp[to][k]) continue;
                g = inv[i + k] * dp[to][k] % mod;
                dp[x][k + 1] += g * w;
                ans += g * _w;
                dp[x][k + 1] %= mod;
                ans %= mod;
            }
        }
    }
    reverse(G[x].begin(), G[x].end());
    tot = 0;
    siz[x] = 1;
    f[x][0] = t[0][0] = 0;
    for (auto to : G[x])
    {
        if (to == fa) continue;
        id[to] = ++tot;
        siz[x] += siz[to];
        for (int i = 0; i <= siz[x]; i++) ++sd, t[tot][i] = 0;
    }
    g[tot + 1][0] = 0, siz[x] = 1;
    reverse(G[x].begin(), G[x].end());
    for (auto to : G[x])
    {
        if (to == fa) continue;
        tot = id[to];
        siz[x] += siz[to];
        for (int i = 0; i <= siz[x]; i++) +sd, g[tot][i] = 0;
    }
    tot = G[x].size();
    // for (int i = 0; i <= tot + 1; i++) for (int j = 0; j <= siz[x]; j++) t[i][j] = g[i][j] = f[i][j] = 0;
    // cerr << tot << " ";
}

// int F[N], GG[N];

signed main()
{
    freopen("data.in", "r", stdin); freopen("data.out", "w", stdout);
    freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);
    ios :: sync_with_stdio(false), cin.tie(0), cout.tie(0);

    // F[0] = 1, F[1] = 2, F[2] = 1;
    // GG[0] = 2, GG[1] = 1, GG[2] = 0;
    // Mul(F, GG, 2, 2, 4);
    // for (int i = 0; i <= 4; i++) cerr << h[i] << ' ';
    int c, T; cin >> c >> T;
    while (T--)
    {
        cin >> n;
        inv[0] = 1;
        for (int i = 1; i < N; i++) inv[i] = qpow(i, mod - 2);
        for (int i = 1, x, y; i < n; i++) cin >> x >> y, G[x].emp(y), G[y].emp(x);
        dfs(1, 0);
        cout << ans << '\n';
        for (int i = 0; i <= n; i++) G[i].clear();
        for (int i = 0; i <= n + 1; i++) for (int j = 0; j <= n; j++) dp[i][j] = f[i][j] = t[i][j] = g[i][j] = 0;
        ans = 0;
        // cerr << sd << ' ';
    }

    return 0;
}
