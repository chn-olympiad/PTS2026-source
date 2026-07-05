#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 9;

int tid, n, m;

vector < int > G[N];

int fa[N], dep[N], st[29][N], lg2[N], dfn[N], idx;

int Min(int x, int y)
{
    return dep[x] < dep[y] ? x : y;
}

int lca(int x, int y)
{
    if (x == y)
        return x;
    x = dfn[x], y = dfn[y];
    if (x > y)
        swap(x, y);
    ++ x;
    int w = lg2[y - x + 1];
    return Min(st[w][x], st[w][y - (1 << w) + 1]);
}

int dis(int x, int y)
{
    return dep[x] + dep[y] - 2 * dep[lca(x, y)];
}

void dfs(int u)
{
    st[0][dfn[u] = ++ idx] = fa[u];
    for (int v : G[u])
        if (v != fa[u])
            fa[v] = u, dep[v] = dep[u] + 1, dfs(v);
}

vector < int > Path(int u, int v)
{
    vector < int > a, b;
    while (u ^ v)
    {
        if (dep[u] > dep[v])
            a.push_back(u), u = fa[u];
        else
            b.push_back(v), v = fa[v];
    }
    a.push_back(u);
    reverse(b.begin(), b.end());
    for (int x : b)
        a.push_back(x);
    return a;
}

namespace TaskA
{
    int rt;
    int chk()
    {
        for (int i = 1;i <= n;++ i)
            if ((int)G[i].size() == n - 1)
            {
                rt = i;
                return 1;
            }
        return 0;
    }
    int f(int x, int y)
    {
        if (rt == x)
            return rt == y ? 1 : 2;
        else
            return (y == x) ? 1 : ((rt == y) ? 2 : 3);
    }
    void main()
    {
        for (int s, t, ox, oy, r;m --;)
        {
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            vector < int > X = !ox ? Path(s, s) : Path(s, t), Y = !oy ? Path(t, t) : Path(s, t);
            int ans = 0;
            for (int x : X)
                for (int y : Y)
                    ans += f(x, y) <= r;
            printf("%d\n", ans);
        }
    }
}

namespace Tasktid2
{
    void main()
    {
        for (int s, t, ox, oy, r;m --;)
        {
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if (ox && oy)
                printf("%d\n", dis(s, t) + 1);
            else if (ox || oy)
                printf("%d\n", 1);
            else
                printf("%d\n", s == t);
        }
    }
}

namespace BF
{
    const int N = 2009;
    int rt;
    vector < int > E[N];
    int gr[N][N], dep[N], lst[N][N];
    int cmp(int x, int y)
    {
        if (x == y)
            return 0;
        if (lst[x][y] == rt)
            return gr[x][y];
        lst[x][y] = rt;
        if (dep[x] > dep[y])
            return gr[x][y] = 1;
        if (dep[x] < dep[y])
            return gr[x][y] = 0;
        int l = 0;
        while (l < (int)E[x].size() && l < (int)E[y].size() && (!cmp(E[x][l], E[y][l]) && !cmp(E[y][l], E[x][l])))
            ++ l;
        if (l == (int)E[x].size() || l == (int)E[y].size())
        {
            if ((int)E[x].size() == (int)E[y].size())
                return gr[x][y] = 0;
            return gr[x][y] = ((int)E[x].size() > (int)E[y].size());
        }
        return gr[x][y] = cmp(E[x][l], E[y][l]);
    }
    void dfs(int u, int fa)
    {
        dep[u] = 0;
        E[u].clear();
        for (int v : G[u])
            if (v != fa)
                E[u].push_back(v), dfs(v, u), dep[u] = max(dep[u], dep[v] + 1);
        sort(E[u].begin(), E[u].end(), cmp);
    }
    int f[N][N], p[N];
    void main()
    {
        for (rt = 1;rt <= n;++ rt)
        {
            dfs(rt, 0);
            for (int i = 1;i <= n;++ i)
                p[i] = i;
            sort(p + 1, p + 1 + n, cmp);
            for (int l = 1, r;l <= n;l = r + 1)
            {
                r = l;
                while (r < n && !cmp(p[r], p[r + 1]))
                    ++ r;
                for (int i = l;i <= r;++ i)
                    f[rt][p[i]] = l;
            }
            // for (int i = 1;i <= n;++ i)
            // {
            //     f[rt][i] = 1;
            //     for (int j = 1;j <= n;++ j)
            //         if (cmp(j, i))
            //             ++ f[rt][i];
            // }
        }
        for (int s, t, ox, oy, r;m --;)
        {
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            vector < int > X = !ox ? Path(s, s) : Path(s, t), Y = !oy ? Path(t, t) : Path(s, t);
            int ans = 0;
            for (int x : X)
                for (int y : Y)
                    ans += f[x][y] <= r;
            printf("%d\n", ans);
        }
    }
}

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d", &tid);
    scanf("%d", &n);
    for (int i = 1, u, v;i < n;++ i)
        scanf("%d%d", &u, &v), G[u].push_back(v), G[v].push_back(u);
    for (int i = 2;i <= n;++ i)
        lg2[i] = lg2[i >> 1] + 1;
    dfs(1);
    for (int i = 1;i <= 20;++ i)
        for (int j = 1;j + (1 << i) - 1 <= n;++ j)
            st[i][j] = Min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
    scanf("%d", &m);
    if (TaskA::chk())
        TaskA::main();
    else if (tid == 2)
        Tasktid2::main();
    else if (n <= 2000)
        BF::main();

    return 0;
}