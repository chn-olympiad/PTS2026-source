#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int Case, n, m;
vector <int> v[N];

void solve1 () {
    int x = 0;
    for (int i = 1; i <= n; ++i)
        if (v[i].size() != 1) {
            x = i; break;
        }
    cin >> m;
    while (m --) {
        int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
        r = min(r, 3);
        if (r == 0) cout << "0\n";
        else if (s == t) cout << "1\n";
        else if (r == 1) {
            if (ox == 0 && oy == 0) cout << "0\n";
            else if (ox == 1 && oy == 0 || ox == 0 && oy == 1) cout << "1\n";
            else {
                if (s == x || t == x) cout << "2\n";
                else cout << "3\n";
            }
        } else if (r == 2) {
            if (ox == 0 && oy == 0) {
                if (s == x || t == x) cout << "1\n";
                else cout << "0\n";
            } else if (ox == 1 && oy == 0 || ox == 0 && oy == 1) cout << "2\n";
            else {
                if (s == x || t == x) cout << "4\n";
                else cout << "7\n";
            }
        } else {
            if (ox == 0 && oy == 0) cout << "1\n";
            else if (ox == 1 && oy == 0 || ox == 0 && oy == 1) {
                if (s == x || t == x) cout << "2\n";
                else cout << "3\n";
            }
            else {
                if (s == x || t == x) cout << "4\n";
                else cout << "9\n";
            }
        }
    }
}

int fa[N][20], dep[N];

void dfs (int x, int fat) {
    dep[x] = dep[fat] + 1, fa[x][0] = fat;
    for (int y : v[x]) {
        if (y == fat) continue ;
        dfs(y, x);
    }
}

int lca (int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int i = 19; i >= 0; --i)
        if (dep[fa[x][i]] >= dep[y]) x = fa[x][i];
    if (x == y) return x;
    for (int i = 19; i >= 0; --i)
        if (fa[x][i] != fa[y][i])
            x = fa[x][i], y = fa[y][i];
    return fa[x][0];
}

int dist (int x, int y) {
    return dep[x] + dep[y] - dep[lca(x, y)] * 2 + 1;
}

void solve2 () {
    dfs(1, 0);
    for (int i = 1; i < 20; ++i)
        for (int j = 1; j <= n; ++j)
            fa[j][i] = fa[fa[j][i - 1]][i - 1];
    cin >> m;
    while (m--) {
        int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
        if (s == t) cout << "1\n";
        else if (ox == 0 && oy == 0) cout << "0\n";
        else if (ox == 0 && oy == 1 || ox == 1 && oy == 0) cout << "1\n";
        else cout << dist(s, t) << '\n';
    }
}

int main (){
    ios::sync_with_stdio(false);
    freopen ("industry.in", "r", stdin);
    freopen ("industry.out", "w", stdout);
    cin >> Case >> n;
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        v[x].push_back(y), v[y].push_back(x);
    }
    if (Case == 1) solve1();
    else if (Case == 2) solve2();
    return 0;
}
