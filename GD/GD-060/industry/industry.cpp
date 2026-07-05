bool stamem;

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

#define MAXN 100005

int Tid;

int n, m;

vector<int> e[MAXN];
int deg[MAXN];

void solvea()
{
    int rt = 0;
    for (int i = 1; i <= n; i++)
    {
        if (deg[i] > deg[rt])
        {
            rt = i;
        }
    }
    while (m--)
    {
        int s, t, x, y, r;
        cin >> s >> t >> x >> y >> r;
        if (x + y == 0)
        {
            if (s == rt)
            {
                cout << (t == s || r >= 2) << '\n';
            }
            else
            {
                cout << (t == s || (t == rt && r >= 2) || (r >= 3)) << '\n';
            }
        }
        else if (x + y == 1)
        {
            if (s == rt)
            {
                cout << 1 + (t != s && r >= 2) << '\n';
            }
            else
            {
                cout << 1 + (t != s && r >= 2) + (t != s && t != rt && r >= 3) << '\n';
            }
        }
        else
        {
            if (s == t)
            {
                cout << 1 << '\n';
            }
            else if (s == rt || t == rt)
            {
                cout << 2 + 2 * (r >= 2) << '\n';
            }
            else
            {
                cout << 3 + 4 * (r >= 2) + 2 * (r >= 3) << '\n';
            }
        }
    }
}

// HLD

int dep[MAXN], fa[MAXN], son[MAXN], siz[MAXN], top[MAXN];

void dfs1(int p, int f)
{
    fa[p] = f;
    dep[p] = dep[f] + 1;
    siz[p] = 1;
    for (int u : e[p])
    {
        if (u == f)
        {
            continue;
        }
        dfs1(u, p);
        siz[p] += siz[u];
        if (siz[u] > siz[son[p]])
        {
            son[p] = u;
        }
    }
}

void dfs2(int p, int t)
{
    top[p] = t;
    if (!son[p])
    {
        return;
    }
    dfs2(son[p], t);
    for (int u : e[p])
    {
        if (u == fa[p] || u == son[p])
        {
            continue;
        }
        dfs2(u, u);
    }
}

void hld()
{
    dfs1(1, 1);
    dfs2(1, 1);
}

int lca(int u, int v)
{
    while (top[u] != top[v])
    {
        if (dep[top[u]] < dep[top[v]])
        {
            swap(u, v);
        }
        u = fa[top[u]];
    }
    if (dep[u] < dep[v])
    {
        swap(u, v);
    }
    return v;
}

int dis(int u, int v)
{
    return dep[u] + dep[v] - 2 * dep[lca(u, v)] + 1;
}

void solveb()
{
    hld();
    while (m--)
    {
        int s, t, x, y, r;
        cin >> s >> t >> x >> y >> r;
        if (x + y == 0)
        {
            cout << (s == t) << '\n';
        }
        else if (x + y == 1)
        {
            cout << 1 << '\n';
        }
        else
        {
            cout << dis(s, t) << '\n';
        }
    }
}

int md[MAXN], srk[MAXN], rk[MAXN], cp[MAXN];

void dfs3(int p, int f)
{
    md[p] = 1;
    fa[p] = f;
    for (int u : e[p])
    {
        if (u == f)
        {
            continue;
        }
        dfs3(u, p);
        md[p] = max(md[p], md[u] + 1);
    }
}

int cmp(int a, int b)
{
    int x = 0, y = 0;
    if (e[a][x] == fa[a])
    {
        x++;
    }
    if (e[b][y] == fa[b])
    {
        y++;
    }
    while (x < e[a].size() || y < e[b].size())
    {
        if (srk[e[a][x]] != srk[e[b][y]])
        {
            return 1 - 2 * (srk[e[a][x]] < srk[e[b][y]]);
        }
        x++, y++;
    }
    return int(y == e[b].size()) - int(x == e[a].size());
}

void st()
{
    sort(cp + 1, cp + n + 1, [] (int a, int b) {
        return md[a] < md[b];
    });
    for (int i = 1, j; i <= n; i = j + 1)
    {
        j = i;
        while (j < n && md[cp[j + 1]] == md[cp[i]])
        {
            j++;
        }
        for (int k = i; k <= j; k++)
        {
            sort(e[cp[k]].begin(), e[cp[k]].end(), [&] (int a, int b) {
                if (a == fa[cp[k]])
                {
                    return true;
                }
                if (b == fa[cp[k]])
                {
                    return false;
                }
                return srk[a] > srk[b];
            });
        }
        sort(cp + i, cp + j + 1, [] (int a, int b) {
            return cmp(a, b) < 0;
        });
        srk[cp[i]] = i;
        for (int k = i + 1; k <= j; k++)
        {
            srk[cp[k]] = srk[cp[k - 1]] + cmp(cp[k], cp[k - 1]);
        }
    }
    reverse(cp + 1, cp + n + 1);
    rk[cp[1]] = 1;
    for (int i = 2; i <= n; i++)
    {
        if (srk[cp[i]] == srk[cp[i - 1]])
        {
            rk[cp[i]] = rk[cp[i - 1]];
        }
        else
        {
            rk[cp[i]] = i;
        }
    }
}

namespace SLVC
{
int rt, bt;

int dia[MAXN], dir[MAXN];
bool vis[MAXN];

void dfs(int p, int f)
{
    dir[p] = f;
    for (int u : e[p])
    {
        if (vis[u] || u == f)
        {
            continue;
        }
        dfs(u, p);
    }
}

void solvec()
{
    dfs1(1, 0);
    for (int i = 1; i <= n; i++)
    {
        if (dep[i] > dep[rt])
        {
            rt = i;
        }
    }
    dfs1(rt, 0);
    for (int i = 1; i <= n; i++)
    {
        if (dep[i] > dep[bt])
        {
            bt = i;
        }
    }
    for (int i = bt, j = dep[bt]; j; i = fa[i], j--)
    {
        dia[j] = i;
        vis[i] = true;
    }
    for (int i = 1; i <= dep[bt]; i++)
    {
        dfs(dia[i], i >= (dep[bt] >> 1) + 1 ? dia[i - 1] : dia[i + 1]);
    }
    int md = dia[(dep[bt] >> 1) + 1];
    dfs3(md, 0);
    for (int i = 1; i <= n; i++)
    {
        cp[i] = i;
    }
    st();
    while (m--)
    {
        int s, t, r;
        cin >> s >> t >> r >> r >> r;
        if (s != md)
        {
            cout << (t == dir[s]) << '\n';
        }
        else
        {
            cout << (rk[t] <= r) << '\n';
        }
    }
}

}

using SLVC::solvec;

#define MAXD 2005

namespace SLVD
{
    int rks[MAXD][MAXD];
}

void solved()
{
    using namespace SLVD;
    for (int i = 1; i <= n; i++)
    {
        cp[i] = i;
    }
    for (int i = 1; i <= n; i++)
    {
        dfs3(i, 0);
        st();
        copy(rk + 1, rk + n + 1, rks[i] + 1);
    }
    while (m--)
    {
        int s, t, r;
        cin >> s >> t >> r >> r >> r;
        cout << (rks[s][t] <= r) << '\n';
    }
}

bool endmem;
int main()
{
    #ifdef OFFLINE
    fprintf(stderr, "%.3fMiB\n", abs(&stamem - &endmem) / 1048576.);
    #endif
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> Tid;
    cin >> n;
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }
    cin >> m;
    if (Tid == 1)
    {
        return solvea(), 0;
    }
    if (Tid == 2)
    {
        return solveb(), 0;
    }
    if (Tid <= 4)
    {
        return solvec(), 0;
    }
    if (Tid <= 8)
    {
        return solved(), 0;
    }
    return 0;
}
