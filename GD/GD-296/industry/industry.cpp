#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i, s, t) for (int i = s; i <= t; i++)
#define pre(i, s, t) for (int i = s; i >= t; i--)
const int N = 1e5 + 2;
int n;
vector<int> g[N], ss[N];
int dfs(int u, int t, int fa, vector<int> &S) {
    S.push_back(u);
    if (u == t) return 1;
    for (int v : g[u]) if (v != fa)
        if (dfs(v, t, u, S)) return 1;
    S.pop_back();
    return 0;
}
void solve(int u, int fa) {
    for (int v : g[u]) if (v != fa) {
        solve(v, u), ss[u].push_back(v);
        ss[u].insert(end(ss[u]), begin(ss[v]), end(ss[v]));
    } sort(begin(ss[u]), end(ss[u]), greater<int>());
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c; cin >> c >> n;
    rep(i, 1, n - 1) {
        int u, v; cin >> u >> v;
        g[u].push_back(v), g[v].push_back(u);
    }
    int m; cin >> m;
    for (int s, t, ox, oy, r; m-- && cin >> s >> t >> ox >> oy >> r;) {
        vector<int> X, Y;
        if (ox == 0) X.push_back(s);
        else dfs(s, t, 0, X);
        if (oy == 0) Y.push_back(t);
        else dfs(s, t, 0, Y);
        int res = 0;
        for (int x : X) {
            rep(i, 1, n) ss[i].clear();
            solve(x, 0);
            vector<int> l(n + 1), to(n + 1), st(n + 1, 0), q(n + 1);
            iota(begin(l), end(l), 0), iota(begin(st), end(st), 0);
            sort(begin(l) + 1, end(l), [&](int a, int b) {
                int t = min(ss[a].size(), ss[b].size()) - 1;
                rep(i, 0, t) if (ss[a][i] != ss[b][i])
                    return ss[a][i] > ss[b][i];
                if (ss[a].size() != ss[b].size()) return ss[a].size() > ss[b].size();
                return st[b] = a, true;
            });
            rep(i, 1, n) q[l[i]] = i;
            rep(i, 1, n) to[l[i]] = q[st[l[i]]];
            for (int y : Y) {
                if (x == 1 && y == 3) cout << to[y] << '\n';
                res += (to[y] <= r);
            }
        }
        cout << res << '\n';
    }
    return 0;
}
/*
0
7
2 3
6 4
3 6
5 7
1 3
5 1
1
3 1 1 1 2
*/