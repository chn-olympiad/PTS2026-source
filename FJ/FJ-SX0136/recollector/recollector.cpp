#include <bits/stdc++.h>
using namespace std;
#define il inline
#define pb push_back
const int N = 5005, mod = 998244353;
int ID, T, n, ans, iv[N], sz[N], len[N], p[N], f[N][N], inv[N], h[N], H[N], tmp[N];
vector <int> g[N];
il int ad(int x, int y) {return (x + y >= mod ? x + y - mod : x + y);}
il void add(int &x, int y) {if ((x += y) >= mod) x -= mod;}
il int ml(int x, int y) {return 1ll * x * y % mod;}
il void mul(int &x, int y) {x = ml(x, y);}
il int ksm(int a, int b = mod - 2)
{
    int ret = 1;
    while (b)
    {
        if (b & 1) mul(ret, a);
        mul(a, a); b >>= 1;
    }
    return ret;
}
void dfs(int u, int fa)
{
    int son = 0; sz[u] = 1;
    for (int v : g[u]) if (v != fa) dfs(v, u), son++, sz[u] += sz[v];
    if (!son) return f[u][1] = 1, len[u] = 1, void();
    memset(h, 0, sizeof(h)); h[0] = 1; int sl = 0;
    for (int v : g[u]) if (v != fa)
    {
        for (int i = 0; i <= sl; i++) tmp[i] = h[i], h[i] = 0;
        for (int i = 0; i <= sl; i++) for (int j = 1; j <= len[v]; j++)
            add(h[i+j], ml(tmp[i], f[v][j]));
        sl += len[v];
    }
    for (int v : g[u]) if (v != fa)
    {
        for (int i = 0; i <= sl; i++) H[i] = 0, tmp[i] = h[i];
        inv[v] = ksm(f[v][len[v]]);
        for (int i = sl; i >= len[v]; i--) 
        {
            int k = ml(tmp[i], inv[v]); H[i-len[v]] = k;
            for (int j = 1; j <= len[v]; j++) add(tmp[i-len[v]+j], ml(mod - k, f[v][j]));
        }
        sl -= len[v];
        for (int i = 0; i <= sl; i++) for (int j = 1; j <= len[v]; j++)
        {
            int prob = ml(ml(H[i], f[v][j]), ml(j, iv[i+j]));
            add(p[v], prob); add(f[u][j+1], prob);
        }
        sl += len[v];
        len[u] = max(len[u], len[v] + 1);
    }
}
int main()
{
    freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    for (int i = 0; i < N; i++) iv[i] = ksm(i);
    cin >> ID >> T;
    while (T--)
    {
        cin >> n; ans = 0;
        for (int i = 1, u, v; i < n; i++) cin >> u >> v, g[u].pb(v), g[v].pb(u);
        dfs(1, 0); for (int i = 2; i <= n; i++) add(ans, ml(ad(1, mod - p[i]), sz[i]));
        cout << ans << "\n";
        for (int i = 0; i <= n; i++)
        {
            g[i].clear();
            len[i] = p[i] = h[i] = H[i] = tmp[i] = inv[i] = 0;
            for (int j = 0; j <= n; j++) f[i][j] = 0;
        }
    }
    return 0;
}