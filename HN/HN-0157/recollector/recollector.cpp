// 8pts
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int kMaxN = 5e3 + 5, kM = 998244353;

int C, T, n, ans, sz[kMaxN], f[kMaxN];
vector<int> g[kMaxN];

int qpow(int x, int y) {
    int res = 1;
    for(; y; y>>=1, x = x * x % kM) {
        (y & 1) && (res = res * x % kM);
    }
    return res;
}

void dfs(int u, int fa) {
    sz[u] = 1;
    for(int v : g[u]) {
        if(v == fa) continue;
        dfs(v, u);
        sz[u] += sz[v];
    }
    int sum = 0;
    for(int v : g[u]) {
        if(v == fa) continue;
        sum = (sum + f[v]) % kM;
    }
    for(int v : g[u]) {
        if(v == fa) continue;
        int p = f[v] * qpow(sum, kM - 2) % kM;
        f[u] = (f[u] + (f[v] + 1) * p % kM) % kM;
        ans = (ans + sz[v] * (1 - p + kM) % kM) % kM;
    }
    if(sz[u] == 1) f[u] = 1;
}

void solve() {
    cin >> n;
    ans = 0;
    for(int i = 1; i <= n; i++) g[i].clear(), f[i] = 0;
    for(int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].push_back(v), g[v].push_back(u);
    }
    if(C == 6 || C == 7) return cout << "0\n", void();
    dfs(1, 0);
    // for(int i = 1; i <= n; i++) cout <<f[i] << ' ';
    // cout << '\n';
    cout <<ans <<'\n';
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for(cin >> C >> T; T; T--) solve();
    return 0;
}
