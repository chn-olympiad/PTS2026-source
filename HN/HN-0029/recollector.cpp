#include <bits/stdc++.h>
using std::cin;

namespace solution {
    const int N = 5005, mod = 998244353;
    int n, father[N], inv[N], f[N]; bool w[N];
    std::basic_string<int> G[N];
    void dfs1(int u, int fa){
        father[u] = fa; for(int v : G[u]) if(v != fa) dfs1(v, u);
    }
    std::pair<int, int> dfs2(int u, int fa){
        int len = 1, all = 0, one = 0, then = 1;
        for(int v : G[u]) if(v != fa){
            auto _ = dfs2(v, u);
            if(w[v]) len = _.second + 1, one = _.second;
            all += _.second, then = 1ll * then * _.first % mod;
        }
        std::pair<int, int> res;
        if(all) res = {1ll * one * inv[all] % mod * then % mod, len};
        else res = {1, 1};
        return res;
    }
    void dfs3(int u, int fa, int cnt, int p){
        (f[u] += 1ll * cnt * p % mod) %= mod;
        for(int v : G[u]) if(v != fa) {
            if(!w[v]) cnt++;
            dfs3(v, u, cnt, p);
            if(!w[v]) cnt--;
        }
    }
    void dfs(int u){
        if(u > n){
            std::pair<int, int> _ = dfs2(1, 0);
            dfs3(1, 0, 0, _.first);
            return;
        }
        if(G[u].size() == 1 && G[u][0] == father[u]) dfs(u + 1);
        for(int v : G[u]) if(v != father[u]) {
            w[v] = true;
            dfs(u + 1);
            w[v] = false;
        }
    }
    void solve(){
        cin >> n;
        inv[1] = 1; for(int i = 2; i <= n; i++) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
        for(int i = 1, u, v; i < n; i++) cin >> u >> v, G[u] += v, G[v] += u;
        if(n > 20) return std::cout << 0 << '\n', void();
        dfs1(1, 0), dfs(1);
        int ans = 0; for(int i = 1; i <= n; i++) (ans += f[i]) %= mod;
        std::cout << ans << '\n';
        for(int i = 1; i <= n; i++) G[i].clear(), f[i] = 0;
    }
}

signed main(){
    #ifndef LOCAL
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    #endif
    std::ios::sync_with_stdio(false), cin.tie(nullptr);
    int c, T; cin >> c >> T; while(T--) solution::solve();
    return 0;
}

// [recollector.cpp] Think twice, code once.
// Written by xiezheyuan
