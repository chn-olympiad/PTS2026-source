// 对不起
// 谢谢你
#include <bits/stdc++.h>
using namespace std;
bool ST;
constexpr int N = 5010, P = 998244353, G = 3;
inline int add(int x, int y) { if (x + y >= P) return x + y - P; return x + y; }
inline int sub(int x, int y) { if (x - y < 0) return x - y + P; return x - y; }
inline int mul(int x, int y) { return 1ll * x * y % P; }
inline void Add(int &x, int y) { x = add(x, y); }
inline void Sub(int &x, int y) { x = sub(x, y); }
inline void Mul(int &x, int y) { x = mul(x, y); }
inline int qpow(int x, int y = P - 2) {
    int z = 1;
    while (y) {
        if (y & 1) Mul(z, x);
        Mul(x, x);
        y >>= 1;
    }
    return z;
}
int Gi = qpow(G), Inv;
int n;
vector<int> g[N];
int ans;
int sz[N];
int I[N];
int f[N][N], pre[N][N], suf[N][N];
int F[N][N];
int h[N];
int inv[N];
int adj[N], cnt;
int r[N], l, lim = 1;
void ntt(int a[], int type) {
    for (int i = 0; i < lim; i++) {
        if (i > r[i]) swap(a[i], a[r[i]]);
    }
    for (int x = 2; x <= lim; x <<= 1) {
        int Wn = qpow(type == 1 ? G : Gi, (P - 1) / x);
        for (int i = 0; i < lim; i += x) {
            int W = 1;
            for (int j = 0; j < (x >> 1); j++, Mul(W, Wn)) {
                int A = a[i + j], B = mul(a[i + j + (x >> 1)], W);
                a[i + j] = add(A, B);
                a[i + j + (x >> 1)] = sub(A, B);
            }
        }
    }
}
// n^3 小常数做法
namespace Sub1 {
    void dfs1(int u, int fa) {
        sz[u] = 1;
        for (int v : g[u]) if (v != fa) {
            dfs1(v, u);
            sz[u] += sz[v];
        }
        cnt = 0;
        for (int v : g[u]) if (v != fa) adj[++cnt] = v;
        if (cnt == 0) {
            f[u][1] = 1;
            return ;
        }
        pre[0][0] = 1;
        for (int i = 1, tot = 0; i <= cnt; i++) {
            for (int j = 0; j <= n; j++) pre[i][j] = 0;
            for (int j = 0; j <= tot; j++) {
                for (int k = 0; k <= sz[adj[i]]; k++) {
                    Add(pre[i][j + k], mul(pre[i - 1][j], f[adj[i]][k]));
                }
            }
            tot += sz[adj[i]];
        }
        for (int j = 0; j <= n; j++) suf[cnt + 1][j] = 0;
        suf[cnt + 1][0] = 1;
        for (int i = cnt, tot = 0; i >= 1; i--) {
            for (int j = 0; j <= n; j++) suf[i][j] = 0;
            for (int j = 0; j <= tot; j++) {
                for (int k = 0; k <= sz[adj[i]]; k++) {
                    Add(suf[i][j + k], mul(suf[i + 1][j], f[adj[i]][k]));
                }
            }
            tot += sz[adj[i]];
        }
        for (int i = 1, tot = 0; i <= cnt; i++) {
            for (int x = 0; x <= sz[u]; x++) h[x] = 0;
            for (int x = 0; x <= tot; x++) if (pre[i - 1][x]) {
                for (int y = 0; y <= sz[u] - tot - sz[adj[i]] - 1; y++) if (suf[i + 1][y]) {
                    Add(h[x + y], mul(pre[i - 1][x], suf[i + 1][y]));
                }
            }
            tot += sz[adj[i]];
            for (int x = 0; x <= sz[u] - sz[adj[i]] - 1; x++) if (h[x]) {
                for (int y = 0; y <= sz[adj[i]]; y++) {
                    int val = mul(h[x], mul(f[adj[i]][y], mul(y, inv[x + y])));
                    Add(ans, mul(val, sz[u] - sz[adj[i]] - 1));
                    Add(f[u][y + 1], val);
                }
            }
        }
    }
}
// n^2 log n 大常数做法
namespace Sub2 {
    void dfs1(int u, int fa) {
        sz[u] = 1;
        for (int v : g[u]) if (v != fa) {
            dfs1(v, u);
            sz[u] += sz[v];
        }
        cnt = 0;
        for (int v : g[u]) if (v != fa) adj[++cnt] = v;
        if (cnt == 0) {
            f[u][1] = 1;
            F[u][1] = 1;
            ntt(F[u], 1);
            return ;
        }
        for (int i = 0; i < lim; i++) pre[0][i] = I[i];
        for (int i = 1; i <= cnt; i++) {
            for (int j = 0; j < lim; j++) pre[i][j] = mul(pre[i - 1][j], F[adj[i]][j]);
        }
        for (int i = 0; i < lim; i++) suf[cnt + 1][i] = I[i];
        for (int i = cnt; i >= 1; i--) {
            for (int j = 0; j < lim; j++) suf[i][j] = mul(suf[i + 1][j], F[adj[i]][j]);
        }
        for (int i = 1, tot = 0; i <= cnt; i++) {
            for (int x = 0; x < lim; x++) h[x] = mul(pre[i - 1][x], suf[i + 1][x]);
            ntt(h, -1);
            for (int x = 0; x < lim; x++) Mul(h[x], Inv);

            tot += sz[adj[i]];
            for (int x = 0; x <= sz[u] - sz[adj[i]] - 1; x++) if (h[x]) {
                for (int y = 0; y <= sz[adj[i]]; y++) {
                    int val = mul(h[x], mul(f[adj[i]][y], mul(y, inv[x + y])));
                    Add(ans, mul(val, sz[u] - sz[adj[i]] - 1));
                    Add(f[u][y + 1], val);
                    Add(F[u][y + 1], val);
                }
            }
        }
        ntt(F[u], 1);
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) g[i].clear();
    for (int i = 1; i <= n; i++) inv[i] = qpow(i);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    ans = 0;
    memset(f, 0, sizeof f);
    memset(F, 0, sizeof F);
    if (n <= 1500) {
        Sub2::dfs1(1, 0);
    } else {
        Sub1::dfs1(1, 0);
    }
    cout << ans << "\n";
}
bool ED;
int main() {
    cerr << (&ED - &ST) / 1024.0 / 1024.0 << "\n";
    ios::sync_with_stdio(false), cin.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    while (lim < 1500) {
        lim <<= 1;
        l++;
    }
    for (int i = 0; i < lim; i++) {
        r[i] = (r[i >> 1] >> 1) | ((i & 1) << (l - 1));
    }
    // F[0] = 1, F[1] = 2, F[2] = 3;
    // H[0] = 2, H[1] = 3;
    // ntt(F, 1), ntt(H, 1);
    // for (int i = 0; i < lim; i++) Mul(F[i], H[i]);
    // ntt(F, -1);
    // int inv = qpow(lim);
    // for (int i = 0; i < lim; i++) Mul(F[i], inv);

    Inv = qpow(lim);
    I[0] = 1;
    ntt(I, 1);

    int c, T;
    cin >> c >> T;
    while (T--) {
        solve();
    }
}