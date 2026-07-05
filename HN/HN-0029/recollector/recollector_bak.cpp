#include <bits/stdc++.h>
using std::cin;

namespace solution {
    const int N = 5005, mod = 998244353;
    int n, f[N][N], g[N][N], b[N], lst[N], inv[N];
    int h[N][N];
    std::basic_string<int> G[N];
    void R(int& x){ if(x >= mod) x -= mod; }
    void dfs1(int u, int fa){
        if(G[u].size() == 1 && G[u][0] == fa){
            f[u][1] = 1; return;
        }
        for(int v : G[u]) if(v != fa) dfs1(v, u);
        for(int v : G[u]) if(v != fa) {
            std::fill(b, b + n + 1, 0), b[0] = 1;
            for(int w : G[u]) if(w != fa){
                if(w != v){
                    std::copy(b, b + n + 1, lst), std::fill(b, b + n + 1, 0);
                    for(int j = 1; j <= n; j++){
                        for(int k = n; k >= j; k--) R(b[k] += 1ll * lst[k - j] * f[w][j] % mod);
                    }
                }
                else{
                    std::copy(b, b + n + 1, lst), std::fill(b, b + n + 1, 0);
                    for(int j = 1; j <= n; j++){
                        for(int k = n; k >= j; k--) R(b[k] += 1ll * lst[k - j] * f[w][j] % mod * j % mod);
                    }
                }
            }
            for(int i = 1; i <= n; i++) R(g[u][v] += 1ll * b[i] * inv[i] % mod);
            for(int i = 1; i < n; i++) R(f[u][i + 1] += 1ll * f[v][i] * g[u][v] % mod);
        }
    }
    void dfs2(int u, int fa, int& ans){
        int ret = 0;
        for(int i = 1; i <= n; i++) R(ans += 1ll * h[u][i] * f[u][i] % mod), R(ret += 1ll * h[u][i] * f[u][i] % mod);
        std::cerr << u << ' ' << ret << '\n';
        for(int v : G[u]) if(v != fa) {
            for(int i = 1; i <= n; i++){
                for(int w : G[u]) if(w != fa) {
                    std::fill(b, b + n + 1, 0), b[0] = 1;
                    for(int x : G[u]) if(x != fa){
                        std::copy(b, b + n + 1, lst), std::fill(b, b + n + 1, 0);
                        if(x == v && x == w){
                            for(int k = n; k >= i; k--) R(b[k] += 1ll * lst[k - i] * i % mod * h[u][i + 1] % mod);
                        }
                        else if(x == v && x != w){
                            for(int k = n; k >= i; k--) R(b[k] += lst[k - i]);
                        }
                        else if(x == w){
                            for(int j = 1; j <= n; j++){
                                for(int k = n; k >= j; k--) R(b[k] += 1ll * lst[k - j] * f[x][j] % mod * j % mod * (h[u][j + 1] + 1) % mod);
                            }
                        }
                        else{
                            for(int j = 1; j <= n; j++){
                                for(int k = n; k >= j; k--) R(b[k] += 1ll * lst[k - j] * f[x][j] % mod);
                            }
                        }
                    }
                    int sum = 0; for(int j = 1; j <= n; j++) R(sum += 1ll * b[j] * inv[j] % mod);
                    R(h[v][i] += sum);
                }
            }
            dfs2(v, u, ans);
        }
    }
    void solve(){
        cin >> n;
        inv[1] = 1; for(int i = 2; i <= n; i++) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
        for(int i = 1, u, v; i < n; i++) cin >> u >> v, G[u] += v, G[v] += u;
        int ans = 0; dfs1(1, 0), dfs2(1, 0, ans);
        std::cout << ans << '\n';
        std::cerr << g[1][2] << '\n';
        // for(int i = 1; i <= n; i++){
        //     for(int j = 1; j <= n; j++) std::cerr << h[i][j] << ' ';
        //     std::cerr << '\n';
        // }
    }
}

signed main(){
    #ifndef LOCAL
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    #endif
    std::ios::sync_with_stdio(false), cin.tie(nullptr);
    solution::solve();
    return 0;
}

// [recollector.cpp] Think twice, code once.
// Written by xiezheyuan
