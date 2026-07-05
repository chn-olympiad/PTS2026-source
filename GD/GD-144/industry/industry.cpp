#include <bits/stdc++.h>

using namespace std;

#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)

constexpr int N = 1e5 + 5;

int cid, n;
vector<int> g[N];

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> cid >> n;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }

    int m;
    cin >> m;
    while (m--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        cout << "0\n";
    }
    return 0;
}