#include <bits/stdc++.h>
using namespace std;
const int N = 5005, M = N << 1, mod = 998244353;

inline int qmi(int a, int k) {
    int res = 1;
    while (k) {
        if (k & 1) res = res * 1ll * a % mod;
        a = a * 1ll * a % mod, k >>= 1;
    } return res;
}

int c, T, n;
int inv[N];
int h[N], e[M], ne[M], idx;
inline void add(int a, int b) { e[idx] = b, ne[idx] = h[a], h[a] = idx++; }

int sz[N], mxdep[N];
void dfs(int u, int father) {
    sz[u] = 1, mxdep[u] = 0;
    for (int i = h[u]; ~i; i = ne[i]) {
        int v = e[i]; if (v == father) continue;
        dfs(v, u), sz[u] += sz[v], mxdep[u] = max(mxdep[u], mxdep[v]);
    }
    mxdep[u]++;
}

long long ans;
int f[N][N];    // for u, length = i.
int pre[N][N], suf[N][N], presz[N];
int tt[N];
void dfs2(int u, int father) {
    vector<int> son;
    son.clear(), son.push_back(0);
    int cnt = 0;
    for (int i = h[u]; ~i; i = ne[i]) {
        int v = e[i]; if (v == father) continue;
        dfs2(v, u);
        son.push_back(v), ++cnt;
    }
    if (!cnt) return f[u][1] = 1, void();

    for (int i = 1; i <= cnt; i++) presz[i] = presz[i - 1] + sz[son[i]];
    for (int i = 0; i <= cnt + 1; i++)
        for (int j = 0; j <= n; j++) pre[i][j] = suf[i][j] = 0;

    pre[0][0] = suf[cnt + 1][0] = 1;
    for (int i = 1; i <= cnt; i++) {
        int v = son[i];
        for (int j = 0; j <= sz[u]; j++) if (pre[i - 1][j])
            for (int k = 1; k <= min(mxdep[v], n - j); k++) if (f[v][k])
                (pre[i][j + k] += pre[i - 1][j] * 1ll * f[v][k] % mod) %= mod;
    }
    for (int i = cnt; i >= 1; i--) {
        int v = son[i];
        for (int j = 0; j <= sz[u]; j++) if (suf[i + 1][j])
            for (int k = 1; k <= min(mxdep[v], n - j); k++) if (f[v][k])
                (suf[i][j + k] += suf[i + 1][j] * 1ll * f[v][k] % mod) %= mod;
    }

    for (int i = 1; i <= cnt; i++) {
        int v = son[i];
        for (int j = 0; j <= n; j++) tt[j] = 0;
        for (int j = 0; j <= presz[i - 1]; j++) if (pre[i - 1][j])
            for (int k = 0; k <= sz[u] - j; k++) if (suf[i + 1][k]) (tt[j + k] += pre[i - 1][j] * 1ll * suf[i + 1][k] % mod) %= mod;
        for (int s = 0; s <= sz[u]; s++) if (tt[s]) {  //s == j + k
            for (int l = 1; l <= min(mxdep[v], sz[u] - s); l++) if (f[v][l]) {
                int P = tt[s] * 1ll * f[v][l] % mod;
                (ans += P * 1ll * (sz[u] - 1 - sz[v]) % mod * l % mod * inv[s + l] % mod) %= mod;
                (f[u][l + 1] += P * 1ll * l % mod * inv[s + l] % mod) %= mod;
            }
        }
    }
        // for (int j = 1; j <= n; j++) if (f[u][j]) cout << '\t' << u << ' ' << j << ' ' << f[u][j] << endl;
}

void solve() {
    scanf("%d", &n), idx = 0, ans = 0ll;
    for (int i = 1; i <= n; i++) h[i] = -1;
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= n; j++) f[i][j] = 0;
    for (int i = 1, a, b; i < n; i++) scanf("%d%d", &a, &b), add(a, b), add(b, a);
    dfs(1, 0);
    dfs2(1, 0);
    printf("%lld\n", ans);
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for (int i = 1; i <= 5000; i++) inv[i] = qmi(i, mod - 2);
    scanf("%d%d", &c, &T);
    while (T--) solve();
    return 0;
}