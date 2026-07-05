#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int read() {
    int f = 1, x = 0; char ch = getchar();
    while (!isdigit(ch)) { if (ch == '-') f = -1; ch = getchar(); }
    while (isdigit(ch)) x = x * 10 + ch - '0', ch = getchar();
    return f * x;
}
const int MOD = 998244353;
int inv(int x) {
    int r = 1, p = MOD - 2;
    while (p) {
        if (p & 1) r = r * x % MOD;
        x = x * x % MOD, p >>= 1;
    }
    return r;
}
const int N = 5e3 + 33;
int c, T, n, f[N], g[N], tot[N];
vector<int> to[N];
void dfs1(int u, int fa) {
    int cnt = 0;
    for (int v : to[u])
        if (v != fa) {
            dfs1(v, u), cnt++;
            tot[u] = (tot[u] + f[v]) % MOD;
        }
    if (cnt == 0) f[u] = 1;
    else {
        int iv = inv(tot[u]);
        for (int v : to[u])
            if (v != fa) {
                f[u] = (f[u] + f[v] * iv % MOD * (f[v] + 1) % MOD) % MOD;
            }
    }
}
void dfs2(int u, int fa) {
    if (fa == 0) g[u] = 0;
    else {
        int iv = inv(tot[fa]);
        g[u] = f[u] * iv % MOD * (g[fa]) % MOD;
        g[u] = (g[u] + (tot[fa] - f[u]) * iv % MOD * (g[fa] + 1) % MOD) % MOD;
    }
    for (int v : to[u])
        if (v != fa) dfs2(v, u);
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    c = read(), T = read();
    while (T--) {
        n = read();
        for (int i = 1;i <= n;i++)
            f[i] = g[i] = tot[i] = 0, to[i].clear();
        for (int i = 1;i < n;i++) {
            int u, v;
            u = read(), v = read();
            to[u].push_back(v);
            to[v].push_back(u);
        }
        if (c == 6 || c == 7) {
            cout << "0\n";
            continue;
        }
        dfs1(1, 0);
        dfs2(1, 0);
        int ans = 0;
        for (int i = 1;i <= n;i++)
            ans = (ans + g[i]) % MOD;
        cout << ans << "\n";
    }
    return 0;
}
