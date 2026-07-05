#include <bits/stdc++.h>

using namespace std;

using i64 = long long;
using u64 = unsigned long long;

constexpr int mod = 998244353;
constexpr int N = 5e3 + 6;

int n;
vector<int> g[N];
i64 p[N][N], E[N];
// double p[N][N], E[N];
i64 s[N];
int it[N];
bool vis[N][N];
vector<int> l[N];

i64 qpow(i64 a, i64 p) {
    i64 b = a % mod, ret = 1;
    while (p) {
        if (p & 1) {
            ret = ret * b % mod;
        }
        b = b * b % mod;
        p >>= 1;
    }
    return ret;
}

void dfs(int u, int f) {
    int cntson = 0;
    s[u] = 1;
    for (int v : g[u]) {
        if (v == f) {
            continue;
        }
        cntson++;
        dfs(v, u);
        s[u] += s[v];
    }
    if (cntson == 0) {
        p[u][1] = 1;
        l[u].push_back(1);
        vis[u][1] = 1;
        return;
    } else {
        i64 tot = 1;
        vector<int> son;
        for (int v : g[u]) {
            if (v == f) {
                continue;
            }
            tot *= (i64)l[v].size();
            son.push_back(v);
            it[v] = 0;
            E[u] = (E[u]+ E[v]) % mod;
        }
        for (int i = 1; i <= tot; i++) {
            i64 P = 1, fm = 0;
            // double P = 1, fm = 0;
            for (int j = 0; j < cntson; j++) {// calc zhe zhong qing kuang chu xian de  gai lv
                int now = son[j];
                P = P * p[now][l[now][it[now]]] % mod;
                // P = P * p[now][l[now][it[now]]];
                fm += l[now][it[now]];
            }
            for (int j = 0; j < cntson; j++) {// mei ju na yi ge hai zi zuo wei zhong hai zi
                int now = son[j];
                p[u][l[now][it[now]] + 1] = (p[u][l[now][it[now]] + 1] + P * l[now][it[now]] % mod * qpow(fm, mod - 2) % mod) % mod;
                // p[u][l[now][it[now]] + 1] += P * l[now][it[now]] / fm;
                if (!vis[u][l[now][it[now]] + 1]) {
                    l[u].push_back(l[now][it[now]] + 1);
                    vis[u][l[now][it[now]] + 1] = 1;
                }
                E[u] = (E[u] + (s[u] - 1 - s[now]) * P % mod * l[now][it[now]] % mod * qpow(fm, mod - 2) % mod) % mod;
                // E[u] += (s[u] - 1 - s[now]) * P * l[now][it[now]] / fm;
            }
            it[son[cntson - 1]]++;
            for (int k = cntson - 1; k >= 1; k--) {// mo ni xun huan
                if (it[son[k]] >= l[son[k]].size()) {
                    it[son[k]] = 0;
                    it[son[k - 1]]++;
                }
            }
        }
    }
}

void solve () {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        g[i].clear();
        l[i].clear();
        it[i] = 0;
        E[i] = 0;
        s[i] = 0;
        for (int j = 1; j <= n; j++) {
            p[i][j] = vis[i][j] = 0;
        }
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    cout << E[1] % mod << '\n';
    // cout << (i64)117 * qpow((i64)20, mod - 2) % mod << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    int c, t;
    cin >> c >> t;
    while (t--) {
        solve();
    }

    return 0;
}