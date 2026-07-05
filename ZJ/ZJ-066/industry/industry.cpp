#include <bits/stdc++.h>

using i64 = long long;

constexpr int N = 100005;

int n, q;
std::vector<int> adj[N];

namespace Subtask1 {
    void solve() {
        int root = -1;
        for (int i = 0; i < n; i++) if (adj[i].size() == n - 1) root = i;
        while (q--) {
            int s, t, os, ot, r;
            std::cin >> s >> t >> os >> ot >> r;
            s--, t--, r--;

            std::vector<int> sp, tp;
            if (os == 0) sp.push_back(s);
            else {
                sp.push_back(s);
                if (s == root) {
                    if (t != root) sp.push_back(t);
                } else {
                    if (t == root) sp.push_back(t);
                    else if (t != s) {
                        sp.push_back(t);
                        sp.push_back(root);
                    }
                }
            }
            if (ot == 0) tp.push_back(t);
            else {
                tp.push_back(t);
                if (t == root) {
                    if (s != root) tp.push_back(s);
                } else {
                    if (s == root) tp.push_back(s);
                    else if (t != s) {
                        tp.push_back(s);
                        tp.push_back(root);
                    }
                }
            }

            int ans = 0;
            for (int x : sp) for (int y : tp) {
                if (x == root) {
                    if (y == x) ans++;
                    else ans += (r >= 1);
                } else {
                    if (y == x) ans++;
                    else if (y == root) ans += (r >= 1);
                    else ans += (r >= 2);
                }
            }

            std::cout << ans << "\n";
        }
    }
}

namespace Subtask2 {
    int parent[N], d[N];
    constexpr int logN = 21;
    int st[N][logN];
    void dfs(int x) {
        st[x][0] = parent[x];
        for (int i = 0; i + 1 < logN; i++) {
            if (st[x][i] == -1) st[x][i + 1] = -1;
            else st[x][i + 1] = st[st[x][i]][i];
        }
        for (int y : adj[x]) if (y != parent[x]) {
            d[y] = d[x] + 1;
            parent[y] = x;
            dfs(y);
        }
    }
    int lca(int x, int y) {
        if (d[x] < d[y]) std::swap(x, y);
        for (int k = logN - 1; k >= 0; k--) if (st[x][k] != -1 && d[st[x][k]] >= d[y]) x = st[x][k];
        if (x == y) return x;
        for (int k = logN - 1; k >= 0; k--) if (st[x][k] != st[y][k]) x = st[x][k], y = st[y][k];
        return parent[x];
    }
    int dist(int x, int y) {
        return d[x] + d[y] - 2 * d[lca(x, y)];
    }
    void solve() {
        parent[0] = -1;
        dfs(0);
        while (q--) {
            int s, t, os, ot, r;
            std::cin >> s >> t >> os >> ot >> r;
            s--, t--, r--;

            int ans = 0;
            if (os + ot == 1) ans = 1;
            else if (os + ot == 0) ans = (s == t);
            else ans = dist(s, t) + 1;

            std::cout << ans << "\n";
        }
    }
}

namespace Subtask3 {
    constexpr int M = 2005;
    int rk[M][M], d[M], parent[M];
    std::vector<int> dep[M], v[M]; 
    void dfs(int x) {
        for (int y : adj[x]) if (y != parent[x]) {
            parent[y] = x;
            dfs(y);
            // std::cerr << x << ", " << d[x] << " " << y << " " << d[y] << "?\n";
            d[x] = std::max(d[x], d[y] + 1);
        }
        dep[d[x]].push_back(x);
    }
    void solve() {
        for (int r = 0; r < n; r++) {
            parent[r] = -1;
            dfs(r);
            int cnt = n;
            for (int cd = 0; cd < n; cd++) {
                for (int i : dep[cd]) {
                    for (int j : adj[i]) if (j != parent[i]) {
                        v[i].push_back(rk[r][j]);
                    }
                    std::sort(v[i].begin(), v[i].end());
                    // v[i].erase(std::unique(v[i].begin(), v[i].end()), v[i].end());
                }
                std::sort(dep[cd].begin(), dep[cd].end(), 
                    [&](int x, int y) {
                        const auto &a = v[x], &b = v[y];
                        for (int i = 0; i < std::min(a.size(), b.size()); i++) {
                            if (a[i] != b[i]) return a[i] > b[i];
                        }
                        return a.size() < b.size();
                    });
                for (int i = 0; i < dep[cd].size(); ) {
                    int j = i + 1;
                    while (j < dep[cd].size() && v[dep[cd][i]] == v[dep[cd][j]]) j++;
                    cnt -= j - i;
                    for (int k = i; k < j; k++) rk[r][dep[cd][k]] = cnt;
                    // if (r == 12)
                    // for (int k = i; k < j; k++) { 
                    //     std::cerr << cd << " " << r << ", " << dep[cd][k] << " " << cnt << "\n";
                    //     for (int p : v[dep[cd][k]]) std::cerr << p << " ";
                    //     std::cerr << "\n";
                    // }
                    i = j;
                }
            }
            assert(cnt == 0);
            for (int i = 0; i < n; i++) {
                dep[i].clear();
                v[i].clear();
                parent[i] = d[i] = 0;
            }
        }
        while (q--) {
            int s, t, os, ot, r;
            std::cin >> s >> t >> os >> ot >> r;
            s--, t--, r--;

            std::cout << /*rk[s][t] << " " << r << " " <<*/ (rk[s][t] <= r) << "\n";
        }
    }
}

namespace Subtask4 {
    int d[N], parent[N];
    std::vector<int> dep[N], v[N]; 
    void dfs1(int x) {
        for (int y : adj[x]) if (y != parent[x]) {
            parent[y] = x;
            dfs1(y);
            d[x] = std::max(d[x], d[y] + 1);
        }
        dep[d[x]].push_back(x);
    }
    std::vector<int> vex;
    std::vector<std::vector<int>> rks;
    void work(int r) {
        std::vector<int> rk(n);
        parent[r] = -1;
        dfs1(r);
        int cnt = n;
        for (int cd = 0; cd < n; cd++) {
            for (int i : dep[cd]) {
                for (int j : adj[i]) if (j != parent[i]) {
                    v[i].push_back(rk[j]);
                }
                std::sort(v[i].begin(), v[i].end());
            }
            std::sort(dep[cd].begin(), dep[cd].end(), 
                [&](int x, int y) {
                    const auto &a = v[x], &b = v[y];
                    for (int i = 0; i < std::min(a.size(), b.size()); i++) {
                        if (a[i] != b[i]) return a[i] > b[i];
                    }
                    return a.size() < b.size();
                });
            for (int i = 0; i < dep[cd].size(); ) {
                int j = i + 1;
                while (j < dep[cd].size() && v[dep[cd][i]] == v[dep[cd][j]]) j++;
                cnt -= j - i;
                for (int k = i; k < j; k++) rk[dep[cd][k]] = cnt;
                i = j;
            }
        }
        assert(cnt == 0);
        for (int i = 0; i < n; i++) {
            dep[i].clear();
            v[i].clear();
            parent[i] = d[i] = 0;
        }
        vex.push_back(r);
        rks.push_back(rk);
    }
    int dis[4][N], p[N];
    void dfs2(int x, int id) {
        for (int y : adj[x]) if (p[x] != y) {
            dis[id][y] = dis[id][x] + 1;
            p[y] = x;
            dfs2(y, id);
        }
    }
    void solve() {
        p[0] = -1;
        dfs2(0, 0);
        int dx = std::max_element(dis[0], dis[0] + n) - dis[0];
        p[dx] = -1;
        dfs2(dx, 1);
        int dy = std::max_element(dis[1], dis[1] + n) - dis[1];
        p[dy] = -1;
        dfs2(dy, 2);
        for (int i = 0; i < n; i++) {
            if (std::abs(dis[1][i] - dis[2][i]) <= 1 && dis[1][i] + dis[2][i] == dis[1][dy]) {
                p[i] = -1;
                dfs2(i, 3);
                work(i);
            }
        }
        assert(vex.size() <= 2);

        while (q--) {
            int s, t, os, ot, r;
            std::cin >> s >> t >> os >> ot >> r;
            s--, t--, r--;

            int f = std::find(vex.begin(), vex.end(), s) - vex.begin();
            if (f != vex.size()) {
                std::cout << (rks[f][t] <= r) << "\n";
            } else {
                std::cout << (p[s] == t) << "\n";
            }
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    int c;
    std::cin >> c;

    std::cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        std::cin >> x >> y;
        x--, y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    std::cin >> q;

    if (c == 1) Subtask1::solve();
    else if (c == 2) Subtask2::solve();
    else if (5 <= c && c <= 8) Subtask3::solve();
    else if (3 <= c && c <= 4) Subtask4::solve();

    return 0;
}