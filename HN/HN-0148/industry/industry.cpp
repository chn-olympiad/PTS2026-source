#include <bits/stdc++.h>

using namespace std;

int c;

namespace S1 {
    const int N = 1e5 + 50;

    int n, m, ctr;
    vector<int> e[N];

    inline int f(int x, int y) {
        if (x == ctr) {
            return y == ctr ? 1 : 2;
        } else {
            return y == x ? 1 : y == ctr ? 2 : 3;
        }
    }

    void solve() {
        cin >> n;
        for (int i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }

        for (int i = 1; i <= n; i++) {
            if (e[i].size() == n - 1) {
                ctr = i;
                break;
            }
        }

        cin >> m;
        for (int s, t, ox, oy, r; m--; ) {
            cin >> s >> t >> ox >> oy >> r;
            vector<int> P;
            if (s == t) {
                P = {s};
            } else if (s == ctr || t == ctr) {
                P = {s, t};
            } else {
                P = {s, t, ctr};
            }
            auto X = ox == 0 ? vector<int>({s}) : P;
            auto Y = oy == 0 ? vector<int>({t}) : P;
            int ans = 0;
            for (int x : X) {
                for (int y : Y) {
                    ans += f(x, y) <= r;
                }
            }
            cout << ans << '\n';
        }
    }
}

namespace S2 {
    const int N = 1e5 + 50;
    const int LG = 19;

    int n, m, fa[N][LG], dep[N];
    vector<int> e[N];

    void dfs(int u, int father, int depth) {
        fa[u][0] = father;
        dep[u] = depth;
        for (int k = 1; k < LG; k++) {
            fa[u][k] = fa[fa[u][k - 1]][k - 1];
        }
        for (int v : e[u]) {
            if (v != father) {
                dfs(v, u, depth + 1);
            }
        }
    }

    int LCA(int x, int y) {
        if (dep[x] > dep[y]) {
            swap(x, y);
        }
        for (int k = LG - 1; k >= 0; k--) {
            if (dep[x] <= dep[fa[y][k]]) {
                y = fa[y][k];
            }
        }
        if (x == y) {
            return x;
        }
        for (int k = LG - 1; k >= 0; k--) {
            if (fa[x][k] != fa[y][k]) {
                x = fa[x][k], y = fa[y][k];
            }
        }
        return fa[x][0];
    }

    void solve() {
        cin >> n;
        for (int i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }

        dfs(1, 0, 1);

        cin >> m;
        for (int s, t, ox, oy, r; m--; ) {
            cin >> s >> t >> ox >> oy >> r;
            if (ox == 0 && oy == 0) {
                cout << (s == t) << '\n';
            } else if (ox == 1 && oy == 1) {
                cout << dep[s] + dep[t] - dep[LCA(s, t)] * 2 + 1 << '\n';
            } else {
                cout << 1 << '\n';
            }
        }
    }
}

namespace S3 {
    const int N = 2005;

    int n, m, fa[N], cnt[N], rk[N], buc[N], f[N][N];
    vector<int> e[N], son[N];

    void dfs(int u, int father) {
        fa[u] = father;
        cnt[u] = 0;
        son[u].clear();
        for (int v : e[u]) {
            if (v != father) {
                cnt[u]++;
                dfs(v, u);
            }
        }
    }

    int cmp(int x, int y) {
        int cx = cnt[x], cy = cnt[y];
        for (int i = 1; i <= min(cx, cy); i++) {
            int sx = son[x][cx - i], sy = son[y][cy - i];
            if (rk[sx] != rk[sy]) {
                return rk[sx] > rk[sy] ? 1 : -1;
            }
        }
        return cx == cy ? 0 : cx > cy ? 1 : -1;
    }

    struct Node {
        int u;
        
        Node(int u) : u(u) {}

        bool operator < (const Node& rhs) const {
            return cmp(u, rhs.u) > 0;
        } 
    };

    bool vis[N];

    void calc(int i) {
        dfs(i, 0);
        priority_queue<Node> q;
        for (int j = 1; j <= n; j++) {
            if (cnt[j] == 0) {
                q.emplace(j);
            }
        }
        int lst = 0, tot = 0;
        while (!q.empty()) {
            int u = q.top().u;
            q.pop();
            if (u == i) {
                rk[u] = ++tot;
                break;
            }
            rk[u] = lst && cmp(u, lst) == 0 ? tot : ++tot;
            lst = u;
            son[fa[u]].push_back(u);
            if (son[fa[u]].size() == cnt[fa[u]]) {
                q.emplace(fa[u]);
            }
        }

        // cerr << i << ":\n";
        // for (int j = 1; j <= n; j++) {
        //     cerr << rk[j] << ' ';
        // }
        // cerr << '\n';

        fill(buc + 1, buc + tot + 2, 0);
        for (int j = 1; j <= n; j++) {
            buc[rk[j]]++;
        }
        for (int j = tot; j >= 1; j--) {
            buc[j] += buc[j + 1];
        }
        for (int j = 1; j <= n; j++) {
            f[i][j] = buc[rk[j] + 1] + 1;
        }
    }

    void solve() {
        cin >> n;
        for (int i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }

        cin >> m;
        for (int s, t, ox, oy, r; m--; ) {
            cin >> s >> t >> ox >> oy >> r;
            if (!vis[s]) {
                calc(s);
                vis[s] = true;
            }
            cout << (f[s][t] <= r) << '\n';
        }
    }
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    cin >> c;
    if (c == 1) {
        S1::solve();
    } else if (c == 2) {
        S2::solve();
    } else {
        S3::solve();
    }
    return 0;
}


/*
oh zrr
ni de jian chi xiang tai yang~~~~~~
wei qi hei de sheng huo
tian shang yi lv jin guang~~~~~~~~

oh zrr
ni que bu ceng zhi dao~~~
ni xin xin nian nian de ta
zai di qiu ling yi ge fang xiang~~~~~~~
*/