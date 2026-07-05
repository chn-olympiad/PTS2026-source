#include<bits/stdc++.h>
#define M 100005
using namespace std;
namespace sub1
{
    int n, m, rt, u[M], v[M];
    bool isrt(int x)
    {
        for(int i = 1; i < n; i++) if(u[i] != x && v[i] != x) return 0;
        return 1;
    }
    vector<int> get(int s, int t)
    {
        vector<int> res;
        if(s == t)
        {
            res.push_back(s);
            return res;
        }
        if(s == rt || t == rt)
        {
            res.push_back(s);
            res.push_back(t);
            return res;
        }
        else
        {
            res.push_back(s);
            res.push_back(t);
            res.push_back(rt);
            return res;
        }
    }
    int calc(int x, int y)
    {
        if(x == rt)
        {
            if(y == rt) return 1;
            return 2;
        }
        else
        {
            if(y == x) return 1;
            if(y == rt) return 2;
            return 3;
        }
    }
    void solve()
    {
        cin >> n;
        for(int i = 1; i < n; i++) cin >> u[i] >> v[i];
        if(isrt(u[1])) rt = u[1];
        else rt = v[1];
        cin >> m;
        for(int i = 1, s, t, os, ot, r; i <= m; i++)
        {
            cin >> s >> t >> os >> ot >> r;
            vector<int> vs, vt;
            if(os == 0) vs.push_back(s);
            else vs = get(s, t);
            if(ot == 0) vt.push_back(t);
            else vt = get(s, t);
            int ans = 0;
            for(auto t : vs) for(auto t1 : vt) ans += (calc(t, t1) <= r);
            cout << ans << '\n';
        }
    }
}
namespace sub2
{
    int n, m, rt, x, y, sz[M], top[M], dep[M], fa[M], hson[M];
    vector<int> v[M];
    void dfs(int x, int ft)
    {
        fa[x] = ft;
        sz[x] = 1;
        dep[x] = dep[ft] + 1;
        for(auto t : v[x]) if(t != ft)
        {
            dfs(t, x);
            sz[x] += sz[t];
            if(sz[t] > sz[hson[x]]) hson[x] = t;
        }
    }
    void dfs1(int x, int tp)
    {
        top[x] = tp;
        if(hson[x]) dfs1(hson[x], tp);
        for(auto t : v[x]) if(t != fa[x] && t != hson[x]) dfs1(t, t);
    }
    int LCA(int x, int y)
    {
        while(top[x] != top[y])
        {
            if(dep[top[x]] > dep[top[y]]) x = fa[top[x]];
            else y = fa[top[y]];
        }
        if(dep[x] > dep[y]) return y;
        return x;
    }
    void solve()
    {
        cin >> n;
        for(int i = 1, x, y; i < n; i++) cin >> x >> y, v[x].push_back(y), v[y].push_back(x);
        dfs(1, 0);
        //return;
        dfs1(1, 1);
        cin >> m;
        for(int i = 1, s, t, os, ot, r; i <= m; i++)
        {
            cin >> s >> t >> os >> ot >> r;
            if(os == 0 && ot == 0)
            {
                if(s == t) cout << 1 << '\n';
                else cout << 0 << '\n';
            }
            else if(os + ot == 1)
            {
                cout << 1 << '\n';
            }
            else
            {
                cout << dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1 << '\n';
            }
        }
    }
}
#undef M
#define M 2005
namespace sub5678
{
    int n, m, dep[M], a[M][M], id[M], rk[M][M];
    vector<int> v[M], g[M];
    void get(int x, int ft, int rt)
    {
        g[rt].push_back(x);
        for(auto t : v[x]) if(t != ft) get(t, x, rt);
    }
    void dfs(int x, int ft)
    {
        dep[x] = dep[ft] + 1;
        if(v[x].size() == 1 && v[x][0] == ft)
        {
            g[x].clear();
            g[x].push_back(n + 1);
            return;
        }
        g[x].clear();
        for(auto t : v[x]) if(t != ft)
        {
            dfs(t, x);
            get(t, x, x);
        }
    }
    bool cmp(int x, int y)
    {
        if(a[x][y] == 0) return 1;
        if(a[x][y] == 1) return 0;
        if(x < y) return 1;
        return 0;
    }
    void solve()
    {
        cin >> n;
        for(int i = 1, x, y; i < n; i++) cin >> x >> y, v[x].push_back(y), v[y].push_back(x);
        for(int i = 1; i <= n; i++) a[i][n + 1] = 1, a[n + 1][i] = 0;
        for(int i = 1; i <= n; i++)
        {
            dfs(i, 0);
            iota(id + 1, id + n + 1, 1);
            sort(id + 1, id + n + 1, [&](int x, int y){
                if(dep[x] != dep[y]) return dep[x] < dep[y];
                return x < y;
            });
            for(int j = n; j >= 1; j--)
            {
                int x = id[j];
                //if(i == 4) cout << x << '\n';
                sort(g[x].begin(), g[x].end(), cmp);
                reverse(g[x].begin(), g[x].end());
                for(int k = j + 1; k <= n; k++)
                {
                    int y = id[k];
                    a[x][y] = -1;
                    for(int l = 0; l < min(g[x].size(), g[y].size()); l++) if(g[x][l] != g[y][l] && a[g[x][l]][g[y][l]] != 2)
                    {
                        if(a[g[x][l]][g[y][l]] == 0) a[x][y] = 0;
                        else a[x][y] = 1;
                    }
                    if(a[x][y] == -1)
                    {
                        if(g[x].size() > g[y].size()) a[x][y] = 1;
                        else if(g[x].size() < g[y].size()) a[x][y] = 0;
                        else a[x][y] = 2;
                    }
                    a[y][x] = min(2, a[x][y] ^ 1);
                    //if(i == 4) cout << x << ' ' << y << ' ' << a[x][y] << '\n';
                }
            }
            for(int j = 1; j <= n; j++)
            {
                rk[i][j] = 1;
                for(int k = 1; k <= n; k++) if(j != k && a[j][k] == 0) rk[i][j]++;
                //if(i == 4) cout << j << ' ' << rk[i][j] << '\n';
            }
        }
        cin >> m;
        for(int i = 1, s, t, os, ot, r; i <= m; i++)
        {
            cin >> s >> t >> os >> ot >> r;
            if(rk[s][t] <= r) cout << "1\n";
            else cout << "0\n";
        }
    }
}
signed main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c;
    cin >> c;
    if(c == 1) sub1::solve();
    if(c == 2) sub2::solve();
    if(c >= 5 && c <= 8) sub5678::solve();
    return 0;
}
