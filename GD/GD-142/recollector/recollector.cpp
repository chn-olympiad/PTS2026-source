#include <algorithm>
#include <iostream>

const int debug = 0;
const int N = 5007, O = 998244353;
typedef long long i64;
#define rep(i,a,b) for(int i(a);i<=(b);++i)

struct mi {
    int x; mi(){}
    mi(int _x): x(_x) {}
    inline int load() { return x; }
};
inline void operator+= (mi& x, const mi& y) { x.x += y.x, x.x -= (x.x >= O) *O; }
inline void operator-= (mi& x, const mi& y) { x.x -= y.x, x.x += (x.x < 0) *O; }
inline mi operator+ (const mi& x, const mi& y) { return x.x + y.x - (x.x + y.x >= O) * O; }
inline mi operator* (const mi& x, const mi& y) { return 1ull * x.x * y.x %O; }
inline std::ostream& operator<< (std::ostream& o, const mi& x) { o << x.x; return o; }

inline mi fpow(mi x, int k) {
mi res = 1;
for(; k; k >>= 1, x = x * x)
        if(k & 1) res = res * x;
    return res;
}
#define inv(x) fpow((x),O-2)

int n;
std::basic_string<int> gr[N];

mi frac[N], ifac[N], inv[N];
void init() {
    frac[0] = 1;
    for(int i = 1; i <= n; ++i) frac[i] = frac[i-1] * i;
    ifac[n] = inv(frac[n]);
    for(int i = n; i >= 1; --i) ifac[i-1] = ifac[i] * i;
    inv[0] = 1;
    for(int i = 1; i <= n; ++i) inv[i] = ifac[i] * frac[i-1];
}

int fa[N], dep[N], siz[N];
mi g[N][N], li[N];
void dfs(int u) {
    siz[u] = 1, dep[u] = 0;
    if(fa[u]) gr[u].erase(std::find(gr[u].begin(), gr[u].end(), fa[u]));
    if(gr[u].empty()) {
        dep[u] = 1, siz[u] = 1, g[u][1] = 1;
        return ;
    }
    for(int& v: gr[u]) fa[v] = u, dfs(v), siz[u] += siz[v], dep[u] = std::max(dep[u], dep[v] + 1);
    int m = gr[u].size();
    static mi h[N]; static int dp[N];
    h[0] = 1, dp[0] = 0;
    for(int i = 0; i < m; ++i) {
        int v = gr[u][i];
        dp[i+1] = dp[i] + dep[v];
        for(int j = dp[i] + 1; j <= dp[i+1]; ++j) h[j] = 0;
        for(int j = dp[i]; j >= 0; --j) {
            if(h[j].load()) {
                for(int k = 0; k <= dep[v]; ++k) {
                    h[j+k] += h[j] * g[v][k];
                }
            }
            h[j] = 0;
        }
    }
    int d = dp[m];
    rep(i, 0, dep[u]) g[u][i] = 0;
    for(int i = 0; i < m; ++i) {
        int v = gr[u][i];
        mi iv = inv(g[v][dep[v]]);
        static mi t[N], r[N];
        rep(i, 0, d) r[i] = h[i], t[i] = 0;
        for(int j = d; j >= 0; --j) {
            if(r[j].load()) {
                mi rt = r[j] * iv; int p = j-dep[v];
                t[p] = rt;
                for(int k = 0; k <= dep[v]; ++k) {
                    r[k+p] -= rt * g[v][k];
                }
            }
        }
        li[v] = 0;
        rep(k, 0, d-dep[v]) rep(j, 1, dep[v]) if(t[k].load()) {
            g[u][j+1] += j * inv[j+k] * t[k] * g[v][j];
            li[v] += k * inv[j+k] * t[k] * g[v][j];
        }
    }
}

inline void solve() {
    std::cin >> n, init();
    rep(i, 1, n) gr[i].clear();
    for(int t = n, a, b; --t; ) {
        std::cin >> a >> b;
        gr[a] += b, gr[b] += a;
    }
    fa[1] = 0, dfs(1);
    mi ans = 0;
    rep(i, 1, n) ans += li[i] * siz[i];
    std::cout << ans << "\n";
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
    int c, t; std::cin >> c >> t; while(t--) solve();
}
