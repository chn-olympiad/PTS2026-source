#include <bits/stdc++.h>
const int N = 5e3 + 10, mod = 998244353;
int cid, T, n, f[N][N], g[2][N][N], Inv[N], sz[N], G[N][N];
int s1[N], s2[N], tmp[N], fa[N], S[2][N], las[N], nex[N];
std::vector <int> e[N], son[N];
int qpow (int x, int y) {
    int ans = 1;
    while (y) {
        if (y & 1) ans = 1ll * ans * x % mod;
        y >>= 1, x = 1ll * x * x % mod;
    }
    return ans;
}
void dfs (int u, int from) {
    sz[u] = 1;
    for (int i = 0; i < e[u].size (); i++) {
        int v = e[u][i];
        if (v == from) continue;
        dfs (v, u);
        sz[u] += sz[v];
        son[u].push_back (v);
    }
    if (!son[u].size ()) {
        f[u][1] = 1;
        return ;
    }
    for (int i = 0; i < son[u].size (); i++) {
        if (!i) S[0][son[u][i]] = sz[son[u][i]], las[son[u][i]] = 0;
        else S[0][son[u][i]] = S[0][son[u][i - 1]] + sz[son[u][i]], las[son[u][i]] = son[u][i - 1];
    }
    for (int i = son[u].size () - 1; i >= 0; i--) {
        if (i == son[u].size () - 1) S[1][son[u][i]] = sz[son[u][i]], nex[son[u][i]] = 0;
        else S[1][son[u][i]] = S[1][son[u][i + 1]] + sz[son[u][i]], nex[son[u][i]] = son[u][i + 1];
    }
    for (int i = 1; i <= n; i++) g[0][son[u][0]][i] = f[son[u][0]][i];
    // if (u == 2) printf ("g = %d  %d\n", g[0][4][1], f[4][1]);
    for (int i = 1, sum = sz[son[u][0]]; i < son[u].size (); i++) {
        int v = son[u][i];
        for (int j = 1; j <= n; j++) g[0][v][j] = 0;
        for (int j = 1; j <= sum; j++) {
            for (int k = 1; k <= sz[v]; k++) {
                (g[0][v][j + k] += 1ll * f[v][k] * g[0][son[u][i - 1]][j] % mod) %= mod;
            }
        }
        sum += sz[v];
    }
    for (int i = 1; i <= n; i++) g[1][son[u].back ()][i] = f[son[u].back ()][i];
    if (son[u].size () >= 2) {
        for (int i = son[u].size () - 2, sum = sz[son[u].back ()]; i >= 0; i--) {
            int v = son[u][i];
            for (int j = 1; j <= n; j++) g[1][v][j] = 0;
            for (int j = 1; j <= sum; j++) {
                for (int k = 1; k <= sz[v]; k++) {
                    (g[1][v][j + k] += 1ll * f[v][k] * g[1][son[u][i + 1]][j] % mod) %= mod;
                }
            }
            sum += sz[v];
        }        
    }
    // if (u == 2) printf ("g = %d  %d  %d\n", g[0][4][1], son[u][0], f[4][1]);
    for (int i = 0; i < son[u].size (); i++) {
        int v = son[u][i];
        for (int x = 0; x <= S[0][las[v]]; x++) {
            for (int y = 0; y <= S[1][nex[v]]; y++) {
                (G[v][x + y] += 1ll * g[0][las[v]][x] * g[1][nex[v]][y] % mod) %= mod;
                // if (v == 5) printf ("%d %d  %d %d %d  %d\n", g[0][las[v]][x], g[1][nex[v]][y], x, y);
            }
        }
    }
    for (int v : e[u]) {
        if (v == from) continue;
        for (int i = 1; i <= sz[v] + 1; i++) {
            for (int x = 0; x <= S[0][las[v]] + S[1][nex[v]]; x++) {
                int ans = 1ll * (i - 1) * f[v][i - 1] % mod * G[v][x] % mod * Inv[x + i - 1] % mod;
                (f[u][i] += ans) %= mod;
                // if (u == 1 && i == 3) printf ("v = %d  x = %d  %d\n", v, x, ans);
            }
        }
    }
}
int main () {
    freopen ("recollector.in", "r", stdin);
    freopen ("recollector.out", "w", stdout);
    scanf ("%d%d", &cid, &T);
    for (int i = 1; i < N; i++) Inv[i] = qpow (i, mod - 2);
    g[0][0][0] = g[1][0][0] = 1;
    while (T--) {
        scanf ("%d", &n);
        for (int i = 1; i < n; i++) {
            int u, v;
            scanf ("%d%d", &u, &v);
            e[u].push_back (v);
            e[v].push_back (u);
        }
        dfs (1, 0);
        for (int u = 1; u <= n; u++) {
            int ans = 0;
            for (int i = 1; i <= n; i++) (ans += f[u][i]) %= mod;
            // if (ans != 1) printf ("u = %d  ans = %d\n", u, ans);
        }
        // printf ("f = %d  %d  %d  %d\n", f[2][2], f[3][1], g[0][2][2], G[3][2]);
        int ans = 0;
        for (int v = 2; v <= n; v++) {
            for (int i = 1; i <= sz[v]; i++) {
                for (int x = 0; x <= S[0][las[v]] + S[1][nex[v]]; x++) {
                    int y = 1ll * x * f[v][i] % mod * G[v][x] % mod * Inv[x + i] % mod;
                    (ans += 1ll * sz[v] * y % mod) %= mod;
                }
            }
        }
        printf ("%d\n", ans);
        for (int i = 1; i <= n; i++)
            e[i].clear (), son[i].clear (), S[0][i] = S[1][i] = sz[i] = las[i] = nex[i] = 0;
        for (int i = 1; i <= n; i++)
            for (int j = 0; j <= n; j++)
                f[i][j] = G[i][j] = g[0][i][j] = g[1][i][j] = 0;
    }
    fclose (stdin);
    fclose (stdout);
    return 0;
}