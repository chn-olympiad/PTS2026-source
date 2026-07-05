#include <bits/stdc++.h>
using namespace std;
using uint = unsigned int; using ll = long long; using ull = unsigned long long; using ld = long double;
using pii = pair<int, int>; using pll = pair<ll, ll>;
void fileIO(const string &s) { freopen((s + ".in").c_str(), "r", stdin); freopen((s + ".out").c_str(), "w", stdout); }
template<typename T> void chkmin(T &a, const T &b) { if(b < a) a = b; }
template<typename T> void chkmax(T &a, const T &b) { if(b > a) a = b; }
int test_id;

namespace star {
    bool check(const vector<vector<int> > &G) {
        int n = G.size();
        for(int u = 0; u < n; u++) if(G[u].size() == n - 1) return true;
        return false;
    }
    void solve(int n, const vector<vector<int> > &G) {
        int q; cin >> q;
        // cout << "!\n";

        int x = -1;
        for(int u = 0; u < n; u++) if(G[u].size() == n - 1) x = u;

        auto f = [&](int u, int v) -> int { // 返回 f(u, v) 的值
            if(u == x) {
                if(v == x) return 1;
                else return 2;
            } else {
                if(v == u) return 1;
                else if(v == x) return 2;
                else return 3;
            }
        };

        while(q--) {
            int s, t, o_x, o_y, r; cin >> s >> t >> o_x >> o_y >> r;
            s--, t--;
            vector<int> X, Y;
            if(o_x == 0) X.emplace_back(s);
            else {
                if(s == x || t == x) X.emplace_back(s), X.emplace_back(t);
                else X.emplace_back(x), X.emplace_back(s), X.emplace_back(t);
            }
            if(o_y == 0) Y.emplace_back(t);
            else {
                if(s == x || t == x) Y.emplace_back(s), Y.emplace_back(t);
                else Y.emplace_back(x), Y.emplace_back(s), Y.emplace_back(t);
            }

            sort(X.begin(), X.end()); X.resize(unique(X.begin(), X.end()) - X.begin());
            sort(Y.begin(), Y.end()); Y.resize(unique(Y.begin(), Y.end()) - Y.begin());

            int ans = 0;
            for(auto u : X) for(auto v : Y) {
                // cout << "f(" << u + 1 << ", " << v + 1 << ") = " << f(u, v) << ", ";
                ans += (f(u, v) <= r);
            }
            cout << ans << "\n";
        }
    }
};

void solution() {
    int n; cin >> n;
    vector<vector<int> > G(n);
    for(int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v; u--, v--;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    if(star::check(G)) { star::solve(n, G); return; }
    int q; cin >> q;
    // cout << "!!!!!\n";
    auto solve = [&](int s, int t) -> int { // 返回 f(x, y) 的值
        vector<int> h(n), fa(n);
        auto dfs = [&](auto &&dfs, int u, int fa_u = -1) -> void {
            h[u] = 1, fa[u] = fa_u;
            for(auto v : G[u]) {
                if(v == fa[u]) continue;
                dfs(dfs, v, u);
                chkmax(h[u], h[v] + 1);
            }
        };
        dfs(dfs, s);
        int ht = h[s];
        vector<vector<int> > pt(ht + 1); // [1, ht]
        for(int u = 0; u < n; u++) pt[h[u]].emplace_back(u);
        vector<int> rk(n); // rk_u 表示在同一层的 rk, 定义为从小到大排序
        for(int u = 0; u < n; u++) if(h[u] == 1) rk[u] = 1;

        // cout << ht << "\n";

        auto comp = [&](int i, int j) -> int {
            // 0: a_i < a_j
            // 1: a_i = a_j
            // 2: a_i > a_j
            if(h[i] != h[j]) return h[i] < h[j];
            vector<pii> pi, pj;
            for(auto v : G[i]) {
                if(v == fa[i]) continue;
                pi.emplace_back(h[v], rk[v]);
            }
            for(auto v : G[j]) {
                if(v == fa[j]) continue;
                pj.emplace_back(h[v], rk[v]);
            }
            sort(pi.begin(), pi.end(), greater<pii>());
            sort(pj.begin(), pj.end(), greater<pii>());

            int ni = pi.size(), nj = pj.size();
            for(int k = 0; k < min(ni, nj); k++) {
                if(pi[k] < pj[k]) return 0;
                else if(pi[k] > pj[k]) return 2;
            }
            if(ni == nj) return 1;
            if(ni < nj) return 0;
            return 2;
        };
        auto bool_comp = [&](int i, int j) -> bool { // <
            int res = comp(i, j);
            if(res == 0) return true;
            return false;
        };

        for(int d = 2; d <= ht; d++) {
            vector<int> p = pt[d];
            sort(p.begin(), p.end(), bool_comp);
            rk[p[0]] = 1;
            for(int i = 1; i < p.size(); i++) {
                if(comp(p[i - 1], p[i]) == 1) rk[p[i]] = rk[p[i - 1]];
                else rk[p[i]] = rk[p[i - 1]] + 1;
            }
        }
        // // for(int u = 0; u < n; u++) {
        //     // cout << u + 1 << ":  h[" << u + 1 << "] = " << h[u] << ", " << "rk[" << u + 1 << "] = " << rk[u] << "\n";
        // // }
        int sum = 0;
        for(int u = 0; u < n; u++) {
            if(u == t) continue;
            if(h[u] > h[t] || (h[u] == h[t] && rk[u] > rk[t])) sum++;
        }
        return sum + 1;
    };
    // cout << solve(0, 0) << "\n";
    // for(int u = 0; u < n; u++) {
    //     for(int v = 0; v < n; v++) {
    //         cout << "f(" << u + 1 << ", " << v + 1 << ") = " << solve(u, v) << ", ";
    //     }
    //     cout << "\n";
    // }
    while(q--) {
        int s, t, o_x, o_y, r; cin >> s >> t >> o_x >> o_y >> r;
        s--, t--;
        int ans = solve(s, t);
        if(ans <= r) cout << "1\n";
        else cout << "0\n";
        // cout << ans << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    fileIO("industry");
    cin >> test_id;
    solution();

    return 0;
}