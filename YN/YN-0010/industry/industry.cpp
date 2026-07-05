#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 10;

int c, n, m, num;
int d[N], dep[N];
int fa[N][20];
vector<int> g[N];

void dfs (int x, int fa) {
    dep[x] = dep[fa] + 1;
    ::fa[x][0] = fa;
    for (int i = 1; i <= 17; i++)
        ::fa[x][i] = ::fa[::fa[x][i - 1]][i - 1];
    for (int i : g[x])
        if (i != fa)
            dfs(i, x);
}

int lca (int x, int y) {
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 17; i >= 0; i--)
        if (dep[fa[x][i]] >= dep[y])
            x = fa[x][i];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; i--)
        if (fa[x][i] != fa[y][i])
            x = fa[x][i], y = fa[y][i];
    return fa[x][0];
}

int sol (int x, int y, int z) {
    if (x == y)
        return 1;
    if (x == num)
        return z >= 2;
    else {
        if (y == num)
            return z >= 2;
        else
            return z >= 3;
    }
}

int main (void) {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    freopen ("industry.in", "r", stdin);
    freopen ("industry.out", "w", stdout);
    cin >> c >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v), g[v].push_back(u);
        d[u]++, d[v]++;
        if (d[u] == n - 1)
            num = u;
        if (d[v] == n - 1)
            num = v;
    }
    if (c == 2)
        dfs(1, 0);
    cin >> m;
    while (m--) {
        int x, y, f1, f2, z;
        cin >> x >> y >> f1 >> f2 >> z;
        if (c == 1) {
            if (x == y)
                cout << "1\n";
            else if (!f1 && !f2)
                cout << sol(x, y, z) << '\n';
            else if (f1 && !f2) {
                int res = sol(num, y, z);
                if (x != num)
                    res += sol(x, y, z);
                if (y != num)
                    res++;
                cout << res << '\n';
            }
            else if (!f1) {
                int res = sol(x, num, z);
                if (x != num)
                    res++;
                if (y != num)
                    res += sol(x, y, z);
                cout << res << '\n';
            }
            else {
                int res = 1;
                if (x != num)
                    res += sol(x, num, z) + sol(num, x, z) + 1;
                if (y != num)
                    res += sol(y, num, z) + sol(num, y, z) + 1;
                if (x != num && y != num)
                    res += sol(x, y, z) + sol(y, x, z);
                cout << res << '\n';
            }
        }
        else if (c == 2) {
            if (!(f1 + f2))
                cout << (x == y) << '\n';
            else if (f1 + f2 == 1)
                cout << 1 << '\n';
            else
                cout << dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1 << '\n';
        }
    }
    return 0;
}