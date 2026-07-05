#include <bits/stdc++.h>
#define For(i, x, y) for (int i = (x); i <= (y); i++)
#define rep(i, x, y) for (int i = (x); i >= (y); i--)
#define pb emplace_back
using namespace std;
const int N = 5005;
const int mod = 998244353;
using vi = vector<int>;
int n, ans;
vi e[N];
int f[N][N], dep[N], g[N], h[N], G[N], H[N], res[N], siz[N];
int inv[N];
#define add(x, y) ((x += y) >= mod && (x -= mod))
int ksm(int x, int y, int p) {
    int v = 1;
    while (y) {
        if (y & 1) v = 1ll * v * x % mod;
        x = 1ll * x * x % mod; y >>= 1;
    }
    return v;
}
void dfs(int x, int fa) {
    siz[x] = 1;
    if (e[x].size() == 1 && x != 1) {
        dep[x] = 1;
        f[x][1] = 1;
        return;
    }
    dep[x] = 0;
    for (int y : e[x]) {
        if (y != fa) {
            dfs(y, x);
            dep[x] = max(dep[x], dep[y] + 1);
            siz[x] += siz[y];
        }
    }
    g[0] = 1;
    int S = 0;
    assert(dep[x] <= siz[x]);
    for (int y : e[x]) {
        if (y != fa) {
            For (i, 0, S + dep[y]) h[i] = 0;
            For (i, 0, S) {
                For (j, 0, dep[y]) {
                    add(h[i + j], 1ll * g[i] * f[y][j] % mod);
                }
            }
            S += dep[y];
            For (i, 0, S) g[i] = h[i];
        }
    }
    for (int y : e[x]) {
        if (y != fa) {
            int d = 0;
            For (i, 0, dep[y]) {
                if (f[y][i]) {
                    d = i;
                    break;
                }
            }
            For (i, 0, S - d) G[i] = g[i + d], res[i] = 0;
            For (i, 0, dep[y] - d) H[i] = f[y][i + d];
            // clear G, H !
            int inv0 = ksm(H[0], mod - 2, mod);
            For (i, 0, S - max(d, dep[y])) {
                res[i] = 1ll * G[i] * inv0 % mod;
                For (j, 1, min(dep[y] - d, S - d - i)) add(G[i + j], mod - 1ll * res[i] * H[j] % mod);
            }
            int sum = 0;
            For (i, 0, S - max(d, dep[y])) {
                if (!res[i]) continue;
                For (j, 1, dep[y]) {
                    if (!f[y][j]) continue; 
                    int p = 1ll * j * inv[i + j] % mod * res[i] % mod * f[y][j] % mod;
                    add(f[x][j + 1], p);
                    add(sum, p);
                }
            }
            add(ans, 1ll * (mod + 1 - sum) * siz[y] % mod);
            For (i, 0, S - d) G[i] = 0;
            For (i, 0, dep[y] - d) H[i] = 0;
        }
    }
    For (i, 0, S) g[i] = 0;
    // clear g !
    return;
}
void Main() {
    cin >> n; ans = 0;
    inv[1] = 1;
    For (i, 2, n) inv[i] = 1ll * inv[mod % i] * (mod - mod / i) % mod;
    For (i, 1, n) {
        e[i].clear();
    }
    For (i, 1, n - 1) {
        int x, y; cin >> x >> y;
        e[x].pb(y); e[y].pb(x);
    } 
    if (n == 1) {
        cout << "0\n";
        return;
    }
    dfs(1, 0);
    cout << ans << '\n';
    For (x, 1, n) {
        For (i, 0, dep[x]) {
            f[x][i] = 0;
        }
    } 
    return;
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int _, T; cin >> _ >> T;
    while (T--) Main();
    return 0;
}