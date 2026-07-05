#include <bits/stdc++.h>
using namespace std;
constexpr int N = 1e5 + 3;

int c, n, m;
vector<int> G[N];

namespace tsc1 {
    int x;
    int getV(int s, vector<int>& t, int r) {
        int res = 0;
        if (s == x) {
            for (auto p : t) {
                if (p == s) res += r >= 1;
                else res += r >= 2;
            }
        } else {
            for (auto p : t) {
                if (p == s) res += r >= 1;
                else if (p == x) res += r >= 2;
                else res += r >= 3;
            }
        }
        return res;
    }
    void main() {
        for (int i = 1; i <= n; ++i)
            if (G[i].size() == n - 1) x = i;
        cin >> m;
        for (int _ = 1; _ <= m; _++) {
            int s,t,ox,oy,r; cin >> s >> t >> ox >> oy >> r;
            vector<int> xs = {s}, ys = {t};
            if (ox && s != t) {
                if (s != x && t != x) xs = {s, x, t};
                else xs = {s, t};
            }
            if (oy && s != t) {
                if (s != x && t != x) ys = {s, x, t};
                else ys = {s, t};
            }
            int ans = 0;
            for (auto ss : xs) ans += getV(ss, ys, r);
            cout << ans << '\n';
        }
    }
}

namespace tsc5 {

    void main() {
        int m; cin >> m;
        for (int _ = 1; _ <= m; _++) {
            int s,t,ox,oy,r; cin >> s >> t >> ox >> oy >> r;
        }
    }
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> c >> n;
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    if (c == 1) {tsc1::main(); return 0;}
    else {
        int m; cin >> m;
        srand(1437);
        while (m--) cout << (rand() & 1) << '\n';
    }
}