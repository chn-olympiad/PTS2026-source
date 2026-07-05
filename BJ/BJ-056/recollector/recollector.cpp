#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll mod = 998244353;
const int maxn = 5005;

vector<int> g[maxn];
ll F[maxn][maxn], ed[maxn], f[maxn];
int h[maxn], son[maxn];

void dfs(int u, int fu)
{
    h[u] = son[u] = 0;
    for (int v : g[u])
    {
        if (v == fu) continue;
        dfs(v, u);
        if (h[u] < h[v] + 1) h[u] = h[v] + 1, son[u] = v;
    }
}

ll G0[maxn], G1[maxn], tmp0[maxn], tmp1[maxn], inv[maxn];

ll fpow(ll a, ll b)
{
    ll ans = 1;
    while (b)
    {
        if (b & 1) ans = ans * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return ans;
}
inline void chkadd(ll &x, ll y) { (x += y) >= mod && (x -= mod); }

void calc(int u, int fu)
{
    int ch = 0;
    for (int i = 0; i <= h[u]; i++) F[u][i] = 0;
    for (int v : g[u])
    {
        if (v == fu) continue;
        ch++, calc(v, u);
    }
    if (!son[u]) return F[u][0] = 1, void();

    int len0 = 0, len1 = h[son[u]];
    for (int i = 0; i <= h[u]; i++) G0[i] = G1[i] = 0; G0[0] = 1;
    for (int i = 0; i <= h[son[u]]; i++) G1[i] = F[son[u]][i];
    for (int v : g[u])
    {
        if (v == fu || v == son[u]) continue;
        for (int j = 0; j <= h[v]; j++)
        {
            if (!F[v][j]) continue;
            for (int i = 0; i <= len0; i++) (tmp0[i + j] += G0[i] * F[v][j]) %= mod;
            for (int i = 0; i <= len1; i++) (tmp1[i + j] += G1[i] * F[v][j]) %= mod;
        }
        len0 += h[v], len1 += h[v];
        for (int i = 0; i <= len0; i++) G0[i] = tmp0[i], tmp0[i] = 0;
        for (int i = 0; i <= len1; i++) G1[i] = tmp1[i], tmp1[i] = 0;
    }
    
    for (int v : g[u])
    {
        if (v == fu) continue;
        if (v == son[u])
        {
            for (int i = 0; i <= len0; i++)
            {
                if (!G0[i]) continue;
                for (int j = 0; j <= h[v]; j++)
                {
                    if (!F[v][j]) continue;
                    ll tmp = F[v][j] * G0[i] % mod * inv[i + j + ch] % mod * (j + 1) % mod;
                    chkadd(F[u][j + 1], tmp), chkadd(ed[v], tmp);
                }
            }
        }
        else
        {
            ll invp = fpow(F[v][h[v]], mod - 2);
            for (int i = len1; i >= h[v]; i--)
            {
                ll nw = 0;
                for (int j = 0; j < h[v]; j++)
                    if (tmp1[i - j]) (nw += tmp1[i - j] * F[v][j]) %= mod;
                tmp1[i - h[v]] = (G1[i] + mod - nw) * invp % mod;
            }
            for (int i = 0; i <= len1 - h[v]; i++)
            {
                for (int j = 0; j <= h[v]; j++)
                {
                    ll tmp = F[v][j] * tmp1[i] % mod * inv[i + j + ch] % mod * (j + 1) % mod;
                    chkadd(F[u][j + 1], tmp), chkadd(ed[v], tmp);
                }
                tmp1[i] = 0;
            }
        }
    }
}

void addup(int u, int fu)
{
    for (int v : g[u])
    {
        if (v == fu) continue;
        f[v] = f[u] + 1 + mod - ed[v]; while (f[v] >= mod) f[v] -= mod;
        addup(v, u);
    }
}

void work()
{
    int n; cin >> n;
    for (int i = 1; i <= n; i++) ed[i] = 0, g[i].clear();
    inv[1] = 1; for (int i = 2; i <= n; i++) inv[i] = inv[mod % i] * (mod - mod / i) % mod;
    for (int i = 1; i < n; i++)
    {
        int u, v; cin >> u >> v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    dfs(1, 0);
    calc(1, 0);
    f[1] = 0, addup(1, 0);
    ll ans = 0; for (int i = 1; i <= n; i++) ans += f[i];
    cout << ans % mod << "\n";
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(false), cin.tie(0);

    int cid, T; cin >> cid >> T;
    while (T--) work();
    return 0;
}