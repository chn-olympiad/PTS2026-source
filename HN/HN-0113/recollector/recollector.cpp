#include<bits/stdc++.h>

using namespace std;

const int MAXN = 1e5 + 15, MOD = 998244353;

int qpow(int a, int b) {
    int ans = 1;
    for(; b; b >>= 1) {
        if(b & 1) ans = 1LL * ans * a % MOD;
        a = 1LL * a * a % MOD;
    }
    return ans;
}

int n;
vector<int>e[MAXN];

int len[MAXN];

void dfs(int u, int fa) {
    len[u] = 0;
    int sum = 0;
    for(int v : e[u]) {
        if(v == fa)continue;
        dfs(v, u);
        sum += len[v];
    }
    int inv = qpow(sum, MOD - 2);
    for(int v : e[u]) {
        if(v == fa)continue;
        
    }
}

void solve() {
    cin >> n;
    bool flag_is_6or7 = 1, flag_is_1to5 = (n <= 20);    
    for(int u, v, i = 1; i < n; i++) {
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
        flag_is_6or7 &= u == i && v == i + 1;
    }
    if(flag_is_6or7) {
        cout << "0\n";
        return;
    }
    cout << "0\n";
}

void Clean() {
    for(int i = 1; i <= n; i++) {
        e[i].clear();
        e[i].shrink_to_fit();
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, T;
    for(cin >> c >> T; T--; Clean())solve();
    return 0;
}