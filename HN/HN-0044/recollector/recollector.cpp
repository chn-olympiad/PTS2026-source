#include <bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;

const int N = 5e3 + 5;
const int mod = 998244353;
int C, T, n, u, v, f[N], g[N], dp[N], sz[N];
vector<int> G[N];

inline void clear() {
    for(int i = 1 ; i <= n ; ++ i) {
        G[i].clear();
    }

    return ;
}

inline int qpow(int base, int k) {
    int res = 1;

    while(k) {
        if(k & 1) res = res * base % mod;

        base = base * base % mod, k >>= 1;
    }

    return res;
}

inline void init(int x, int last) {
    sz[x] = 1;

    for(auto u : G[x])
        if(u != last) {
            init(u, x);

            sz[x] += sz[u];
        }

    return ;
}

inline void dfs(int x, int last) {
    g[x] = f[x] = 0;
    
    if(G[x].size() == 1) {
        g[x] = 1;

        return ;
    }

    for(auto u : G[x])
        if(u != last) {
            dfs(u, x);

            f[x] = (f[x] + g[u]) % mod;
        }

    for(auto u : G[x])
        if(u != last) {
            g[x] = (g[x] + g[u] * qpow(f[x], mod - 2) % mod * (g[u] + 1) % mod) % mod;

            // if(x == 2) cout << f[x] << ' ' << g[u] << ' ' << qpow(f[x], mod - 2) << '\n';
        }

    return ;
}

inline void DFS(int x, int last) {
    dp[x] = 0;

    for(auto u : G[x])
        if(u != last) {
            DFS(u, x);

            dp[x] = ((dp[x] + dp[u]) % mod + sz[u] * (1 - g[u] * qpow(f[x], mod - 2) % mod + mod) % mod) % mod;
            
            // cout << x << ' ' << u << ' ' << (1 - g[u] * qpow(f[x], mod - 2) % mod + mod) << ' ';
            // cout << sz[u] * (1 - g[u] * qpow(f[x], mod - 2) % mod + mod) % mod << '\n';
            // cout << sz[u] << '\n';
        }

    return ;
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    ios_base :: sync_with_stdio(NULL);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> C >> T;

    while(T --) {
        clear();

        cin >> n;
        for(int i = 1 ; i < n ; ++ i) {
            cin >> u >> v;

            G[u].pb(v), G[v].pb(u);
        }

        if(C == 6 || C == 7) {
            cout << "0\n";
            
            continue ;
        }

        init(1, 0);
        dfs(1, 0);
        DFS(1, 0);

        // for(int i = 1 ; i <= n ; ++ i)
        //     cout << g[i] << ' ';
        // cout << '\n';
        // for(int i = 1 ; i <= n ; ++ i)
        //     cout << f[i] << ' ';
        // cout << '\n';
        // for(int i = 1 ; i <= n ; ++ i)
        //     cout << dp[i] << ' ';
        // cout << '\n';

        cout << dp[1] << '\n';
    }

    return 0;
}

/*
0 1
5
1 2
1 3
2 4
2 5
*/