#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5, nn = 2005;
int n, m, d[N], dep[N], s[N][30], o[nn], b[nn][nn];
vector<int> G[N], a[N];
void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1, s[u][0] = fa;
    for (int i = 1; i <= 25; i++) {
        s[u][i] = s[s[u][i - 1]][i - 1];
    }
    for (int v : G[u]) {
        if (v == fa) continue;
        dfs(v, u);
    }
}
int lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int i = 25; i >= 0; i--) {
        if (dep[s[x][i]] >= dep[y]) x = s[x][i];
    }
    if (x == y) return x;
    for (int i = 25; i >= 0; i--) {
        if (s[x][i] != s[y][i]) x = s[x][i], y = s[y][i];
    }
    return s[x][0];
}
void dsf(int u, int fa) {
    for (int v : G[u]) {
        if (v == fa) continue;
        dsf(v, u);
        d[u] = max(d[u], d[v] + 1);
        a[u].push_back(d[v] + 1);
    }
    if (a[u].empty()) a[u].push_back(0);
    sort(a[u].begin(), a[u].end(), greater<int>());
}
bool cmp(int x, int y) {
    return a[x] > a[y];
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c;
    cin >> c >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v); G[v].push_back(u);
    }
    dfs(1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n;j++) a[j].clear(), d[j] = 0;
        dsf(i, 0);
        for (int j = 1; j <= n; j++) o[j]=j;
        sort(o + 1, o + n + 1, cmp);
        for (int j = 1; j <= n; j++) {
            if (j > 1 && a[o[j]] == a[o[j - 1]]) b[i][o[j]] = b[i][o[j - 1]];
            else b[i][o[j]] = j;
        }
//        for (int j = 1;j<=n;j++)cout<<b[i][j]<<' ';cout<<endl;
    }
    cin >> m;
    int x = G[1][0];
    if (G[x].size() < n - 1) x = 1;
    while (m--) {
        int s, t, o1, o2, r;
        cin >> s >> t >> o1 >> o2 >> r;
        if (c == 1) {
            if (o1 == 0) {
                if (s == x) {
                    if (t == x) cout<<1<<endl;
                    else if (o2 == 0) cout << (r >= 2)<<endl;
                    else cout << 1 + (r >= 2) << endl;
                } else {
                    if (o2 == 0) {
                        int dd;
                        if (t == s) dd = 1;
                        else if (t == x) dd = 2;
                        else dd = 3;
                        cout << (dd <= r) << endl;
                    } else {
                        if (s == t) cout<<1<<endl;
                        if (t == x) cout<<min(2, r)<<endl;
                        else cout<<min(3, r)<<endl;
                    }
                }
            } else {
                if (o2 == 0) {
                    if (s == t) cout<<1<<endl;
                    else if (s == x||t==x) cout << 1 + (r >= 2)<<endl;
                    else cout << 1 + (r >= 2) + (r >= 3) << endl;
                } else {
                    if (s == t) cout<<1<<endl;
                    else if (s==x||t==x) cout<<2*(1+(r>=2))<<endl;
                    else cout<<3+(r>=2)*4 + (r>=3)*2<<endl;
                }
            }
        }
        if (c == 2) {
            if (o1 == 0 && o2 == 0) cout << (s == t) << endl;
            else if (o1 + o2 == 1) cout << 1 << endl;
            else cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << endl;
        }
        if (c >= 4 && c <= 8) {
            cout << (b[s][t] <= r) << endl;
        }
    }
    return 0;
}
