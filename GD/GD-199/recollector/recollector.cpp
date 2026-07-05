#include <bits/stdc++.h>
using namespace std;

constexpr int MOD = 998244353, N = 5005;
typedef pair<int,int> pii;
typedef long long ll;
vector<pii> A[N];
vector<int> G[N], son[N];
int fa[N], ans[N];

int qpow(int b, int p) {
    int r = 1;
    while (p) {
        if (p & 1) r = 1ll * r * b % MOD;
        b = 1ll * b * b % MOD;
        p >>= 1;
    }
    return r;
}
void dfs(int u) {
    for (auto v : G[u]) if (v != fa[u]) {
        fa[v] = u; dfs(v); son[u].emplace_back(v);
    }
}
void query(int u) {
    if (son[u].size() == 0) {
        A[u].emplace_back(1,1);
        return;
    }
    for (auto v : son[u]) query(v);
    map<int,int> p;
    vector<int> ptrs(son[u].size(), 0);
    while (true) {
        int sum_f = 0, sum_x = 1;
        for (int i = 0; i < son[u].size(); ++i) sum_f += A[son[u][i]][ptrs[i]].second;
        for (int i = 0; i < son[u].size(); ++i) sum_x = 1ll * sum_x * A[son[u][i]][ptrs[i]].first % MOD;
        for (int i = 0; i < son[u].size(); ++i) {
            int len = A[son[u][i]][ptrs[i]].second;
            ans[son[u][i]] = ((ll)ans[son[u][i]] + 1ll * sum_x * (sum_f - len) % MOD * qpow(sum_f, MOD-2) % MOD) % MOD;
            p[len+1] = ((ll)p[len+1] + 1ll * sum_x * len % MOD * qpow(sum_f, MOD-2) % MOD) % MOD;
        }
        ptrs.back()++;
        bool stop = false;
        for (int i = ptrs.size() - 1; i >= 0; --i) {
            if (ptrs[i] == A[son[u][i]].size()) {
                ptrs[i] = 0;
                if (i == 0) {
                    stop = true;
                    break;
                }
                ptrs[i-1]++;
            } else break;
        }
        if (stop) break;
    }
    for (auto _ : p) {
        A[u].emplace_back(_.second, _.first);
    }
}
void dfs2(int u) {
    for (auto v : son[u]) {
        ans[v] = (ans[v] + ans[u]) % MOD;
        dfs2(v);
    }
}
void sol() {
    int n; cin >> n;
    for (int i = 1; i <= n; ++i)
        G[i].resize(0), son[i].resize(0), ans[i] = fa[i] = 0, A[i].resize(0);
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    dfs(1);
    query(1);
    dfs2(1);
    int ans_g = 0;
    for (int i = 1; i <= n; ++i) ans_g = (ans_g + ans[i]) % MOD;
    cout << ans_g << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, t; cin >> c >> t;
    while (t--) sol();
    return 0;
}