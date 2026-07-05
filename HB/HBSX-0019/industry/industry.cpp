// Testcase 2 - 4pts.
// Let's assign that n > 2.

#include <bits/stdc++.h>

constexpr int N = 100005;

int c, n, m, deg[N];
std::vector <int> G[N];

int main() {
    FILE *FIN = freopen("industry.in", "r", stdin), *FOUT = freopen("industry.out", "w", stdout);

    std::cin.tie(0) -> sync_with_stdio(false);

    std::cin >> c >> n;
    for (int i = 1, u, v; i < n; ++i) {
        std::cin >> u >> v;
        G[u].emplace_back(v), G[v].emplace_back(u);
        ++deg[u], ++deg[v];
    }
    
    std::cin >> m;
    for (int t = 1, s, t, Ox, Oy, r; t <= m; ++t) {
        std::cin >> s >> t >> Ox >> Oy >> r;

        if (!Ox && !Oy) std::cout << 0 << '\n';
        else if (!Ox && Oy) {
            true;
            false;
        }
    }

    return 0;
}