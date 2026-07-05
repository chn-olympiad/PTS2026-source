#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e5 + 10;
int n, m, rt, d[N];
int e[N * 2], ne[N * 2], h[N], idx;
int top[N], sz[N], fa[N], son[N], d[N]; 

void add(int a, int b)
{
    e[idx] = b, ne[idx] = h[a], h[a] = idx ++ ;
}

void dfs1(int u, int father, int dep)
{
    sz[u] = 1, fa[u] = father, d[u] = dep;
    for (int i = h[u]; i != -1; i = ne[i])
    {
        int j = e[i];
        if (j == father) continue;
        dfs1(j, u, dep + 1);
        sz[u] += sz[j];
        if (sz[j] > sz[son[u]]) son[u] = j;
    }
}

void dfs2(int u, int t)
{
    top[u] = t;
    if (son[u]) dfs2(son[u], t);
    for (int i = h[u]; i != -1; i = ne[i])
    {
        int j = e[i];
        if (j == fa[u] || j == son[u]) continue;
        dfs2(j, j);
    }
}

int lca(int x, int y)
{
    while (top[x] != top[y])
    {
        if (d[top[x]] > d[top[y]]) swap(x, y);
        x = fa[top[x]];
    }
    if (d[x] > d[y]) swap(x, y);
    return x;
}

signed main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    memset(h, -1, sizeof h);
    int c;
    cin >> c >> n;
    for (int i = 1; i <= n - 1; i ++ )
    {
        int x, y;
        cin >> x >> y;
        add(x, y), add(y, x);
        d[x] ++ , d[y] ++ ;
        if (d[x] == n - 1) rt = x;
        if (d[y] == n - 1) rt = y; 
    }

    dfs1(1, 0, 1);
    dfs2(1, 1);

    cin >> m;
    while (m -- )
    {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        int f = lca(s, t);
        int cnt = d[s] + d[t] - d[f] - d[fa[f]];
        if (oy == 0 && ox == 0) cout << (s == t) << endl;
        else if (ox == 1 && oy == 1) cout << cnt << endl;
        else cout << 1 << endl;
    }

    return 0;
}