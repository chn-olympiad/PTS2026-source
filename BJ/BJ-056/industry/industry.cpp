#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int maxn = 1e5 + 5;

namespace Solve1
{
    vector<int> g[maxn];

    void Solve()
    {
        int n; cin >> n;
        for (int i = 1; i < n; i++)
        {
            int u, v; cin >> u >> v;
            g[u].emplace_back(v), g[v].emplace_back(u);
        }
        int x = 0;
        for (int i = 1; i <= n; i++) if (g[i].size() == n - 1) { x = i; break; }
        int q; cin >> q;
        for (int Q = 1; Q <= q; Q++)
        {
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            if (s == x && t == x) cout << 1 << "\n";
            else if (s == x)
            {
                if (!ox) cout << oy + (r >= 2) << "\n";
                else cout << oy + (r >= 2) + 1 + oy * (r >= 2) << "\n";
            }
            else if (t == x)
            {
                if (!ox) cout << (r >= 2) + oy << "\n";
                else cout << oy * (r >= 2) + 1 + oy + (r >= 2) << "\n";
            }
            else
            {
                if (!ox && !oy) cout << (r >= 3) << "\n";
                else if (!ox) cout << 1 + (r >= 2) + (r >= 3) << "\n";
                else if (!oy) cout << (r >= 3) + (r >= 2) + 1 << "\n";
                else cout << 3 + (r >= 2) * 4 + (r >= 3) * 2 << "\n";
            }
        }
    }
}

namespace Solve2
{
    vector<int> g[maxn];
    int dep[maxn], fa[maxn], top[maxn], siz[maxn], son[maxn];

    void dfs(int u, int fu)
    {
        fa[u] = fu, dep[u] = dep[fu] + 1, siz[u] = 1;
        for (int v : g[u])
        {
            if (v == fu) continue;
            dfs(v, u), siz[u] += siz[v];
            if (siz[v] > siz[son[u]]) son[u] = v;
        }
    }

    void dfs2(int u, int tp)
    {
        top[u] = tp;
        if (!son[u]) return; dfs2(son[u], tp);
        for (int v : g[u])
            if (v != son[u] && v != fa[u]) dfs2(v, v);
    }

    int lca(int u, int v)
    {
        while (top[u] != top[v]) { if (dep[top[u]] < dep[top[v]]) swap(u, v); u = fa[top[u]]; }
        return dep[u] < dep[v] ? u : v;
    }
    
    void Solve()
    {
        int n; cin >> n;
        for (int i = 1; i < n; i++)
        {
            int u, v; cin >> u >> v;
            g[u].emplace_back(v), g[v].emplace_back(u);
        }
        dfs(1, 0), dfs2(1, 1);
        int q; cin >> q;
        for (int Q = 1; Q <= q; Q++)
        {
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            if (!ox && !oy) cout << (s == t) << "\n";
            else if (ox ^ oy) cout << 1 << "\n";
            else cout << dep[s] + dep[t] - (dep[lca(s, t)] << 1) + 1 << "\n";
        }
    }
}

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false), cin.tie(0);

    int cid; cin >> cid;
    if (cid == 1) return Solve1::Solve(), 0;
    if (cid == 2) return Solve2::Solve(), 0;
    return 0;
}