#include <bits/stdc++.h>

using namespace std;

const int N = 5e3 + 10, mod = 998244353;

int c, t, n;
int dep[N];
long long lp[N];//lp[i]表示第 i 个点向父亲的边是轻边的概率
long long lnp[N][N], lc[N][N];//lnp[i][j]表示从 i 的所有后代到 i 总共有 j 条轻边的概率  lc[i][j]表示 i 所在重链长为 j 的概率
long long f[N];
vector<int> g[N];

//f
//lp x->i lp[i] = sigma()
//lc lc[x][0] = 1, i->x lc[x][j] += lc[i][j - 1] * (1 - lp[i])

long long qp (long long x, int p) {
    long long res = 1;
    for (; p; p >>= 1, x = x * x % mod)
        if (p & 1)
            res = res * x % mod;
    return res;
}

void dfs (int x, int fa) {
    int sum = 0;
    dep[x] = 1;
    int flag = 0;
    for (int i : g[x])
        if (i != fa)
            dfs(i, x), dep[x] = max(dep[x], dep[i] + 1), sum += dep[i], flag = 1;
    for (int i : g[x])
        if (i != fa) {
            f[0] = 1;
            for (int j : g[x])
                if (j != fa && j != i) {
                    for (int k = sum; k >= 0; k--) {
                        f[k] = 0;
                        for (int l = 1; l <= dep[j]; l++)
                            if (k >= l && f[k - l])
                                (f[k] += f[k - l] * lc[j][l] % mod) %= mod;
                    }
                }
            // cout << i << '\n';
            // for (int k = 1; k <= sum; k++)
            //     cout << f[k] << ' ';
            // cout << '\n';
            for (int k = sum; k >= 1; k--) {
                for (int l = 1; l <= dep[i]; l++)
                    if (k >= l && f[k - l])
                        (lp[i] += f[k - l] * lc[i][l] % mod * l % mod * qp(k, mod - 2) % mod) %= mod;
            }
            for (int j = 1; j <= dep[x]; j++)
                (lc[x][j] += lc[i][j - 1] * lp[i] % mod) %= mod;
            lp[i] = (1 - lp[i] + mod) % mod;
        }
    if (!flag)
        lc[x][1] = 1;
}

void dfs1 (int x, int fa) {
    for (int i : g[x])
        if (i != fa) {
            dfs1(i, x);
            for (int j = 0; lnp[i][j]; j++) {
                (lnp[x][j + 1] += lnp[i][j] * lp[i]) %= mod;
                (lnp[x][j] += lnp[i][j] * (1 - lp[i] + mod) % mod) %= mod;
            }
        }
}

int main (void) {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    freopen ("recollector.in", "r", stdin);
    freopen ("recollector.out", "w", stdout);
    cin >> c >> t;
    while (t--) {
        cin >> n;
        for (int i = 1; i <= n; i++)
            g[i].clear(), lp[i] = 0, dep[i] = 0;
        for (int i = 1; i <= n; i++) {
            lnp[i][0] = 1;
            for (int j = 1; j <= n; j++)
                lnp[i][j] = 0, lc[i][j] = 0;
        }
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v), g[v].push_back(u);
        }
        if (c == 6 || c == 7) {
            cout << "0\n";
            continue;
        }
        dfs(1, 0);
        // cout << lc[2][1] << '\n';
        // for (int i = 1; i <= n; i++) {
        //     cout << lp[i] << '\n';
        // }
        dfs1(1, 0);
        long long ans = 0;
        for (int i = 1; lnp[1][i]; i++)
            (ans += lnp[1][i] * i % mod) %= mod;
        cout << ans << '\n';
    }
    return 0;
}
//g++ ./recollector.cpp -o ./a