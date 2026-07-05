#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int tid, n, m, g[N], dep[N], rt, sz[N], hson[N], top[N];
vector<int> e[N];
void init(int u, int fa) {
    dep[u] = dep[fa] + 1, g[u] = fa, sz[u] = 1;
    for (auto v : e[u]) {
        if (v == fa)
            continue;
        init(v, u);
        sz[u] += sz[v];
        if (sz[hson[u]] < sz[v])
            hson[u] = v;
    }
}
void init2(int u, int fa) {
    top[u] = hson[fa] == u ? top[fa] : u;
    for (auto v : e[u]) {
        if (v == fa)
            continue;
        init2(v, u);
    }
}
int lca(int x, int y) {
    while (top[x] ^ top[y]) {
        if (dep[top[x]] < dep[top[y]])
            x ^= y ^= x ^= y;
        x = g[top[x]];
    }
    return dep[x] < dep[y] ? x : y;
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> tid >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        e[x].push_back(y), e[y].push_back(x);
    }
    rt = 1;
    for (int i = 1; i <= n; i++) {
        if (e[i].size() == n - 1)
            rt = i;
    }
    init(rt, 0);
    init2(rt, 0);
    cin >> m;
    while (m--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (tid == 1) {
            if (s == t) {
                cout << 1 << '\n';
                continue;
            }
            if (ox == 0) {
                if (oy == 0) {
                    if (s == rt)
                        cout << (r >= 2) << '\n';
                    else
                        cout << (3 - (t == rt) <= r) << '\n';
                }
                else {
                    if (s == rt)
                        cout << 1 + (r >= 2) << '\n';
                    else
                        cout << 1 + (r >= 2) + (t != rt && r >= 3) << '\n';
                }
            }
            else {
                if (oy == 0) {
                    if (s == rt)
                        cout << 1 + (r >= 2) << '\n';
                    else {
                        if (t == rt)
                            cout << 1 + (r >= 2) << '\n';
                        else
                            cout << 1 + (r >= 2) + (r >= 3) << '\n';
                    }
                }
                else {
                    if (s == rt || t == rt)
                        cout << 2 + (r >= 2) * 2 << '\n';
                    else
                        cout << 3 + (r >= 3) * 2 + (r >= 2) * 4 << '\n';
                }
            }
        }
        else if (tid == 2) {
            if (ox == 0 && oy == 0)
                cout << (s == t) << '\n';
            else if (ox == 1 && oy == 1)
                cout << dep[s] + dep[t] - (dep[lca(s, t)] << 1) + 1 << '\n';
            else
                cout << 1 << '\n';
        }
    }
    return 0;
}