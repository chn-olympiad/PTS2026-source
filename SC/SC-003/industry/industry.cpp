#include <bits/stdc++.h>

using namespace std;

typedef long long lnt;

const int N = 1e5 + 7;

int Tid;

int n, m;
vector<int> e[N];

namespace u1 {
    
    int f(int x, int y) {
        if (x == y) {
            return 1;
        }
        if (e[y].size() != 1) {
            return 2;
        }
        if (e[y][0] == x) {
            return 2;
        }
        return 3;
    }
    
    void solve() {
        for (; m; -- m) {
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            int ans = 0;
            vector<int> X { s };
            vector<int> Y { t };
            vector<int> P { s, t };
            if (t != s) {
                if (e[s].size() == 1) {
                    P.emplace_back(e[s][0]);
                }
                if (e[t].size() == 1) {
                    P.emplace_back(e[t][0]);
                }
            }
            sort(P.begin(), P.end());
            P.erase(unique(P.begin(), P.end()), P.end());
            if (o1) {
                X = P;
            }
            if (o2) {
                Y = P;
            }
            for (auto x : X) {
                for (auto y : Y) {
                    ans += (f(x, y) <= r);
                }
            }
            cout << ans << '\n';
        }
    }
}

namespace u2 {
    
    int dep[N];
    int son[N];
    int top[N];
    int siz[N];
    int far[N];
    
    void dfs1(int u, int fa) {
        u[siz] = 1;
        u[far] = fa;
        u[dep] = fa[dep] + 1;
        for (int v : e[u]) {
            if (v == fa) {
                continue;
            }
            dfs1(v, u);
            u[siz] += v[siz];
            if (u[son][siz] < v[siz]) {
                u[son] = v;
            }
        }
    }
    
    void dfs2(int u, int tp) {
        u[top] = tp;
        if (u[son]) {
            dfs2(u[son], tp);
            for (int v : e[u]) {
                if (v == u[far] || v == u[son]) {
                    continue;
                }
                dfs2(v, v);
            }
        }
    }
    
    int LCA(int x, int y) {
        while (x[top] != y[top]) {
            if (x[top][dep] > y[top][dep]) {
                x = x[top][far];
            } else {
                y = y[top][far];
            }
        }
        if (x[dep] > y[dep]) {
            return y;
        } else {
            return x;
        }
    }
    
    int Dis(int x, int y) {
        return x[dep] + y[dep] - LCA(x, y)[dep] * 2 + 1;
    }
    
    void solve() {
        dfs1(1, 0);
        dfs2(1, 1);
        for (; m; -- m) {
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            if (s == t) {
                cout << 1 << '\n';
            } else if (o1 && o2) {
                cout << Dis(s, t) << '\n';
            } else if (o1 || o2) {
                cout << 1 << '\n';
            } else {
                cout << 0 << '\n';
            }
        }
    }
}

namespace u3 {
    
    const int N = 2007;
    
    int f[N][N];
    int h[N];
    vector<int> g[N];
    
    void dfs1(int u) {
        h[u] = 0;
        for (int v : e[u]) {
            e[v].erase(find(e[v].begin(), e[v].end(), u));
            dfs1(v);
            h[u] = max(h[u], h[v]);
        }
        ++ h[u];
        h[u][g].emplace_back(u);
    }
    
    void dfs2(int u, int fa) {
        for (int v : e[u]) {
            if (v == fa) {
                continue;
            }
            e[v].emplace_back(u);
            dfs2(v, u);
        }
    }
    
    void solve() {
        for (int rt = 1; rt <= n; ++ rt) {
            //cerr << "--------- " << rt << " -----------\n";
            dfs1(rt);
            int rk = n;
            
            auto cmp1 = [&](int x, int y) {
                return f[rt][x] < f[rt][y];
            };
            auto cmp2 = [&](int x, int y) {
                int p = min(e[x].size(), e[y].size());
                for (int i = 0; i < p; ++ i) {
                    if (f[rt][e[x][i]] != f[rt][e[y][i]]) {
                        return f[rt][e[x][i]] < f[rt][e[y][i]];
                    }
                }
                return e[x].size() > e[y].size();
            };
            auto cmp3 = [&](int x, int y) {
                if (e[x].size() != e[y].size()) {
                    return false;
                }
                for (int i = 0; i < (int) e[x].size(); ++ i) {
                    if (f[rt][e[x][i]] != f[rt][e[y][i]]) {
                        return false;
                    }
                }
                return true;
            };
            
            for (int i = 1; i <= h[rt]; ++ i) {
                rk -= g[i].size();
                for (auto u : g[i]) {
                    sort(e[u].begin(), e[u].end(), cmp1);
                }
                sort(g[i].begin(), g[i].end(), cmp2);
                int la = f[rt][g[i][0]] = rk + 1;
                for (int j = 1; j < (int) g[i].size(); ++ j) {
                    if (!cmp3(g[i][j - 1], g[i][j])) {
                        la = rk + j + 1;
                    }
                    f[rt][g[i][j]] = la;
                }
                g[i].clear();
            }
            
            dfs2(rt, 0);
            //for (int i = 1; i <= n; ++ i) {
            //    cerr << f[rt][i] << ' ';
            //}
            //cerr << '\n';
            
        }
        for (; m; -- m) {
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            cout << (f[s][t] <= r) << '\n';
        }
    }
}


void INIT() { }

void WORK() {
    cin >> n;
    for (int i = 2; i <= n; ++ i) {
        int x, y;
        cin >> x >> y;
        e[x].emplace_back(y);
        e[y].emplace_back(x);
    }
    cin >> m;
    if (Tid == 1) {
        u1::solve();
        return;
    }
    if (Tid == 2) {
        u2::solve();
        return;
    }
    if (5 <= Tid && Tid <= 8) {
        u3::solve();
        return;
    }
    
}

#define filename "industry"

int main() {
    #ifdef filename
    freopen(filename ".in", "r", stdin);
    freopen(filename ".out", "w", stdout);
    #endif
    cin.tie(0)->sync_with_stdio(0);
    
    int Turn = 1;
    cin >> Tid;
    //cin >> Turn;
    INIT();
    while (Turn -- ) {
        WORK();
    }
    return 0;
}