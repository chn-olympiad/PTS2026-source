#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 LL;

const int N = 5e3 + 10, mod = 998244353;
vector<int> G[N];

ll n, res;

ll ksm(ll x, ll y) {
    ll ret = 1;
    while(y) {
        if(y & 1) ret = ret * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return ret;
}

ll f[N][N], L[N], sz[N];
ll g[N], h[N];

void dfs(int u, int fa) {
    L[u] = sz[u] = 1;
    ll sum = 0;
    for(int v : G[u]) {
        if(v == fa) continue;;
        dfs(v, u);
        sz[u] += sz[v];
        L[u] = max(L[v] + 1, L[u]);
    }
    if(G[u].size() == 1) f[u][1] = 1;
    for(int i : G[u]) {
        if(i == fa) continue;
        ll d = 0; g[0] = 1;
        for(int v : G[u]) {
            if(i == v || v == fa) continue;
            for(int j = d; j >= 0; j--) {
                if(!g[j]) continue;
                // cout << "))" << i << " " << v << " " << j << " " << g[j] << " " << L[v] << " " << f[v][L[v]] << "\n";
                for(int k = 1; k <= L[v]; k++)
                    h[j + k] = (g[j] * f[v][k] % mod + h[j + k]) % mod; 
            }
            d += L[v];
            for(int j = 0; j <= d; j++)
                g[j] = h[j], h[j] = 0;
        }
        // cout << "$" << i << " " << d << "\n%";
        // for(int j = 0; j <= d; j++)
        //     cout << g[j] << " ";
        // cout << "\n";
        ll ss = 0, cj = 1;
        for(int j = 1; j <= L[i]; j++) {
            if(!f[i][j]) continue;
            for(int k = 0; k <= d; k++) {
                if(!g[k]) continue;
                f[u][j + 1] = (f[u][j + 1] + g[k] * f[i][j] % mod * j % mod * ksm(j + k, mod - 2) % mod) % mod;
                res = (res + g[k] * f[i][j] % mod * k % mod * ksm(j + k, mod - 2) % mod * sz[i] % mod) % mod;
            }
        }
        for(int j = 1; j <= d; j++) g[j] = h[j] = 0;
    }
    // cout << "#" << u << " " << L[u] << " " << res << "\n";
}

void solve() {
    memset(f, 0, sizeof f);
    memset(L, 0, sizeof L);
    memset(sz, 0, sizeof sz);
    cin >> n; res = 0;
    for(int i = 1; i <= n; i++) G[i].clear();
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(1, 0);
    cout << res << "\n";
}
int main() {
    cin.tie(0) -> sync_with_stdio(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int cc, T; cin >> cc >> T;
    while(T--) solve();
    return 0;
}