#include <bits/stdc++.h>

using namespace std;

const int kMaxN = 1e5 + 5, kL = 17;

int Case, n, m, f[kMaxN][kL], dep[kMaxN], rnk[1000][1000];
__uint128_t val[kMaxN], sum[kMaxN];
vector<int> g[kMaxN];

void DfsGetLca(int u, int fa) {
    f[u][0] = fa;
    for (int i = 1; i < kL; i++) {
        f[u][i] = f[f[u][i - 1]][i - 1];
    }
    for (int v : g[u]) {
        if (v != fa) {
            dep[v] = dep[u] + 1;
            DfsGetLca(v, u);
        }
    }
}

int Lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int i = kL - 1; ~i; i--) {
        if (dep[x] - dep[y] >> i & 1) x = f[x][i];
    }
    if (x == y) return x;
    for (int i = kL - 1; ~i; i--) {
        if (f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
    }
    return f[x][0];
}

int Dis(int x, int y) {
    return dep[x] + dep[y] - 2 * dep[Lca(x, y)];
}

void DfsCase56(int u, int fa) {
    int cnt = 0;
    sum[u] = val[u] = 0;
    for (int v : g[u]) {
        if (v != fa) {
            DfsCase56(v, u);
            val[u] += sum[v];
            sum[u] += sum[v];
            cnt++;
        }
    }
    if (cnt == 0) {
        val[u] = sum[u] = 1;
    } else {
        val[u] *= 23;
        sum[u] += val[u];
    }
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    // freopen("industry8.in", "r", stdin);
    // freopen("industry8.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    cin >> Case >> n;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].push_back(v), g[v].push_back(u);
    }
    DfsGetLca(1, 0);
    if (Case == 1) {
        int x = 0;
        for (int i = 1; i <= n; i++) {
            if (g[i].size() > 1) x = i;
        }
        cin >> m;
        auto f = [&](int s, int t) -> int {
            if (s == t) return 1;
            if (s == x || t == x) return 2;
            return 3;
        };
        for (int s, t, ox, oy, r; m; m--) {
            cin >> s >> t >> ox >> oy >> r;
            if (ox == 0 && oy == 0) {
                cout << (f(s, t) <= r) << '\n';
            } else if (ox == 0 && oy == 1) {
                if (s == x && t == x) {
                    cout << "1\n";
                } else if (s == x && t != x) {
                    cout << 1 + (f(s, t) <= r) << '\n';
                } else if (s != x && t == x) {
                    cout << 1 + (f(s, t) <= r) << '\n';
                } else {
                    cout << 1 + (f(s, x) <= r) + (f(s, t) <= r) << '\n';
                }
            } else if (ox == 1 && oy == 0) {
                if (s == x && t == x) {
                    cout << "1\n";
                } else if (s == x && t != x) {
                    cout << 1 + (f(s, t) <= r) << '\n';
                } else if (s != x && t == x) {
                    cout << 1 + (f(s, t) <= r) << '\n';
                } else {
                    cout << 1 + (f(x, t) <= r) + (f(s, t) <= r) << '\n';
                }
            } else {
                if (s == x && t == x) {
                    cout << "1\n";
                } else if (s == x && t != x) {
                    cout << 2 + (f(s, t) <= r) + (f(t, s) <= r) << '\n';
                } else if (s != x && t == x) {
                    cout << 2 + (f(s, t) <= r) + (f(t, s) <= r) << '\n';
                } else {
                    cout << 3 + (f(s, x) <= r) + (f(x, s) <= r) + (f(x, t) <= r) + (f(t, x) <= r) + (f(s, t) <= r) + (f(t, s) <= r) << '\n';
                }
            }
        }
    } else if (Case == 2) {
        cin >> m;
        for (int s, t, ox, oy, r; m; m--) {
            cin >> s >> t >> ox >> oy >> r;
            if (ox == 0 && oy == 0) {
                cout << (s == t) << '\n';
            } else if (ox == 0 && oy == 1) {
                cout << "1\n";
            } else if (ox == 1 && oy == 0) {
                cout << "1\n";
            } else {
                cout << Dis(s, t) + 1 << '\n';
            }
        }
    } else if (Case == 3 || Case == 4) {

    } else if (Case == 5 || Case == 6) {
        for (int i = 1; i <= n; i++) {
            DfsCase56(i, 0);
            for (int j = 1; j <= n; j++) {
                rnk[i][j] = 1;
                for (int k = 1; k <= n; k++) {
                    rnk[i][j] += val[k] > val[j];
                }
            }
        }
        cin >> m;
        for (int s, t, ox, oy, r; m; m--) {
            cin >> s >> t >> ox >> oy >> r;
            cout << (rnk[s][t] <= r) << '\n';
        }
    }
    return 0;
}
// ulimit -s 102400 && g++ -std=gnu++14 -O2 -static -o industry industry.cpp && time ./industry
/*
5
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/