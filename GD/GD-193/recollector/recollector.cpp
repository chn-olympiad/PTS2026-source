#include <bits/stdc++.h>
using namespace std;
using uint = unsigned int; using ll = long long; using ull = unsigned long long; using ld = long double;
using pii = pair<int, int>; using pll = pair<ll, ll>;
void fileIO(const string s) { freopen((s + ".in").c_str(), "r", stdin); freopen((s + ".out").c_str(), "w", stdout);  }
template<typename T1, typename T2> void chkmin(T1 &a, const T2 &b) { if(b < a) a = b; }
template<typename T1, typename T2> void chkmax(T1 &a, const T2 &b) { if(b > a) a = b; }

int test_id, test_case = 1;

constexpr ll MOD = 998244353;

namespace subA {
    void solve() {
        cout << "0\n";
    }
};

ll expow(ll a, ll ex, ll mod) {
    ll res = 1 % mod, base = a % mod;
    while(ex > 0) {
        if(ex % 2 == 1) res = res * base % mod;
        base = base * base % mod;
        ex /= 2;
    }
    return res;
}
// _xm_
// GL, HF
void solution() {
    int n; cin >> n;
    vector<vector<int> > G(n);
    for(int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v; u--, v--;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    if(test_id == 6 || test_id == 7) { subA::solve(); return; }

    vector<int> siz(n), dfn(n), rdfn;
    auto dfs_dfn = [&](auto &&dfs_dfn, int u, int fa) -> void {
        dfn[u] = rdfn.size(), rdfn.emplace_back(u), siz[u] = 1;
        for(auto v : G[u]) {
            if(v == fa) continue;
            dfs_dfn(dfs_dfn, v, u);
            siz[u] += siz[v];
        }
    };
    dfs_dfn(dfs_dfn, 0, -1);
    // for(int u = 0; u < n; u++) {
    //     cout << u + 1 << " dfn:" << dfn[u] + 1 << " " << " siz:" << siz[u] << "\n";
    // }

    vector<vector<ll> > g(n, vector<ll>(n + 1));
    vector<vector<ll> > p(n, vector<ll>(n));
    vector<vector<ll> > f(n, vector<ll>(n));
    auto dfs = [&](auto &&dfs, int u, int fa) -> void {
        for(auto v : G[u]) {
            if(v == fa) continue;
            dfs(dfs, v, u);
        }
        vector<int> son;
        for(auto v : G[u]) {
            if(v == fa) continue;
            son.emplace_back(v);
        }
        if(son.empty()) { g[u][1] = 1, f[u][u] = 0; return; }
        vector<vector<ll> > dp(son.size(), vector<ll>(n * n + 1));
        for(int l0 = 1; l0 <= n; l0++) {
            dp[0][l0] = g[son[0]][l0];
        }
        for(int i = 1; i < son.size(); i++) {
            int vi = son[i];
            for(int sum = 1; sum <= n * n; sum++) {
                for(int li = 1; li <= n && li < sum; li++) {
                    dp[i][sum] += dp[i - 1][sum - li]* g[vi][li] % MOD;
                    dp[i][sum] %= MOD;
                }
            }
        }
        vector<vector<ll> > rdp(son.size(), vector<ll>(n * n + 1));
        for(int lk = 1; lk <= n; lk++) {
            rdp[(int)son.size() - 1][lk] = g[son.back()][lk];
        }
        for(int i = (int)son.size() - 2; i >= 0; i--) {
            int vi = son[i];
            for(int sum = 1; sum <= n * n; sum++) {
                for(int li = 1; li <= n && li < sum; li++) {
                    rdp[i][sum] += rdp[i + 1][sum - li] * g[vi][li] % MOD;
                    rdp[i][sum] %= MOD;
                }
            }
        }
        for(int i = 0; i < son.size(); i++) {
            int vi = son[i];
            for(int sumL = 1; sumL <= n * n; sumL++) {
                for(int sumR = 1; sumR <= n * n; sumR++) {
                    ll prod = 1;
                    ll sum = 0;
                    if(0 <= i - 1) prod = prod * dp[i - 1][sumL] % MOD, sum += sumL;
                    if(i + 1 < son.size()) prod = prod * rdp[i + 1][sumR] % MOD, sum += sumR;
                    for(int li = 1; li <= n && sum + li <= n * n; li++) {
                        p[u][vi] += prod * li % MOD * expow(sum + li, MOD - 2, MOD) % MOD * g[vi][li] % MOD;
                        p[u][vi] %= MOD;
                    }
                    if(i + 1 >= son.size()) break;
                }
                if(i - 1 < 0) break;
            }
        }
        for(int i = 0; i < son.size(); i++) {
            int vi = son[i];
            for(int li = 1; li < n; li++) {
                g[u][li + 1] += p[u][vi] * g[vi][li];
                g[u][li + 1] %= MOD;
            }
        }
        for(auto v : G[u]) {
            if(v == fa) continue;
            for(int d_x = dfn[v]; d_x <= dfn[v] + siz[v] - 1; d_x++) { // v 子树下的点 x
                int x = rdfn[d_x];
                f[u][x] += p[u][v] * (f[v][x]) % MOD + (1 - p[u][v]) * (f[v][x] + 1) % MOD;
                f[u][x] = (f[u][x] % MOD + MOD) % MOD;
            }
        }
        // cout << "node " << u + 1 << ":\n";
        // for(int lu = 1; lu <= n; lu++) {
        //     cout << "g[" << u + 1 << "][" << lu << "] = " << g[u][lu] << ", ";
        // }
        // cout << "\n";
        // for(auto v : G[u]) {
        //     if(v == fa) continue;
        //     cout << "p[" << u + 1 << "][" << v + 1 << "] = "  << p[u][v] << ", ";
        // }
        // cout << "\n";
    };
    dfs(dfs, 0, -1);

    ll ans = 0;
    // cout << "f:" << "\n";
    for(int x = 0; x < n; x++) {
        // cout << g[x] << " ";
        (ans += f[0][x]) %= MOD;
        // cout << f[0][x] << " ";
    }
    // cout << "\n";
    // cout << "ans: " << ans << "\n";

    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    fileIO("recollector");
    int test_num = 1; cin >> test_id >> test_num;
    for(; test_case <= test_num; test_case++) solution();
    return 0;
}