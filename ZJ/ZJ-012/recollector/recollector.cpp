#include <bits/stdc++.h>
using namespace std;
bool f1;
const int N = 5005, mod = 998244353;
int _, T, n, dp[N][N], len[N], hs[N], f[N], g[N], inv[N], buc[N], h[N], sz[N];
vector<int> G[N];
inline int ksm(int x, int y) {
    int res = 1;
    while(y) {
        if(y & 1) res = 1ll * res * x  % mod;
        x = 1ll * x * x % mod, y >>= 1;
    }
    return res;
}
inline void add(int &x, int y) {
    x += y;
    if(x >= mod) x -= mod;
}
inline int pls(int x, int y) {
    x += y;
    if(x >= mod) x -= mod;
    return x;
}
inline void print(int x) {
    for(int i = 1; i <= len[x] + 1; i++) if(dp[x][i]) {
        printf("dp[%d][%d] = %d\n", x, i, dp[x][i]);
    }
}
inline void dfs(int x, int ff) {
    sz[x] = 1;
    for(auto it = G[x].begin(); it != G[x].end(); it++) if((*it) == ff) {
        G[x].erase(it); break ;
    }
    if(G[x].empty()) {
        dp[x][1] = 1; 
        // print(x);
        return ;
    }
    for(int y : G[x]) {
        dfs(y, x), sz[x] += sz[y];
        if(len[y] + 1 > len[x]) len[x] = len[y] + 1, hs[x] = y;
    }
    if(G[x].size() == 1) {
        int y = G[x][0];
        buc[y] = 1;
        for(int i = 1; i <= len[y] + 1; i++) dp[x][i + 1] = dp[y][i]; 
        // print(x);
        return ;
    }
    // cerr << x << ' ' << G[x].size() << '\n';
    // cerr << x << ' ' << hs[x] << '\n';
    int sz = 0;
    for(int y : G[x]) if(y ^ hs[x]) {
        if(!sz) {
            for(int i = 1; i <= len[y] + 1; i++) g[i] = dp[y][i];
            sz = len[y] + 1;
        }
        else {
            for(int i = 1; i <= sz; i++) if(g[i]) for(int j = 1; j <= len[y] + 1; j++) if(dp[y][j]) {
                add(f[i + j], 1ll * g[i] * dp[y][j] % mod);
            }
            sz += len[y] + 1;
            for(int i = 1; i <= sz; i++) g[i] = f[i], f[i] = 0;
        }
    }
    // cerr << g[1] << ' ' << g[2] << '\n';
    {
        int y = hs[x], coef;
        // cerr << g[1] << ' ' << g[2] << ' ' << sz << '\n';
        for(int i = 1; i <= sz; i++) if(g[i]) {
            // cerr << "ok " << i << '\n';
            for(int j = 1; j <= len[y] + 1; j++) if(dp[y][j]) {
                coef = 1ll * g[i] * dp[y][j] % mod * inv[i + j] % mod * j % mod;
                // cerr << i << ' ' << j << ' ' << g[i] << ' ' << dp[y][j] << ' ' << inv[i + j] << ' ' << j << '\n';
                add(dp[x][j + 1], coef), add(buc[y], coef);
                add(f[i + j], 1ll * g[i] * dp[y][j] % mod);
            }
        }
        sz += len[y] + 1;
        for(int i = 1; i <= sz; i++) g[i] = f[i], f[i] = 0;
    }
    for(int y : G[x]) if(y ^ hs[x]) {
        int iv = ksm(dp[y][len[y] + 1], mod - 2);
        for(int i = 1; i <= sz; i++) h[i] = g[i];
        for(int i = sz - len[y] - 1; i; i--) {
            f[i] = 1ll * h[i + len[y] + 1] * iv % mod;
            for(int j = 1; j <= len[y] + 1; j++) if(dp[y][j]) {
                add(h[i + j], mod - 1ll * dp[y][j] * f[i] % mod);
            }
        }
        // for(int i = 1; i <= sz - len[y] - 1; i++) cerr << f[i] << ' ';cerr << '\n';
        int coef;
        for(int i = 1; i <= sz - len[y] + 1; i++) if(f[i]) for(int j = 1; j <= len[y] + 1; j++) if(dp[y][j]) {
            coef = 1ll * f[i] * dp[y][j] % mod * inv[i + j] % mod * j % mod;
            add(dp[x][j + 1], coef), add(buc[y], coef);
        }
        for(int i = 1; i <= sz; i++) f[i] = h[i] = 0;
    }
    for(int i = 1; i <= sz; i++) g[i] = 0;
    // print(x);
}
inline void solve() {
    scanf("%d", &n);
    for(int i = 1, u, v; i < n; i++) {
        scanf("%d%d", &u, &v);
        G[u].emplace_back(v), G[v].emplace_back(u);
    }
    dfs(1, 0);
    int ans = 0;
    for(int i = 2; i <= n; i++) {
        add(ans, 1ll * (1 + mod - buc[i]) * sz[i] % mod);
    }
    printf("%d\n", ans);
}
inline void init(int n) {
    inv[0] = inv[1] = 1;
    for(int i = 2; i <= n; i++) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
}
inline void clr() {
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= len[i] + 1; j++) dp[i][j] = 0;
        len[i] = 0, hs[i] = 0, buc[i] = 0, sz[i] = 0;
        G[i].clear();
    }
}
bool f2;
int main() {
    // printf("%.2lfMB\n", (&f2 - &f1) / 1024.0 / 1024.0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    init(N - 5);
    scanf("%d%d", &_, &T);
    while(T--) {
        solve(), clr();
    }
    return 0;
}