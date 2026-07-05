#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define pii pair <int, int>
#define fi first
#define se second
#define il inline
const int N = 1e5 + 5;
int ID, n, q, rt, md[N], FA[N];
vector <int> g[N], son[N];
int cmp(int u, int v)
{
    if (u == v) return 0;
    if (md[u] > md[v]) return 1;
    if (md[u] < md[v]) return -1;
    int len = min(son[u].size(), son[v].size());
    for (int i = 0; i < len; i++)
    {
        int w = cmp(son[u][i], son[v][i]);
        if (w) return w;
    }
    if (son[u].size() == son[v].size()) return 0;
    if (son[u].size() == len) return -1;
    return 1;
}
il bool cmp2(int u, int v)
{
    int w = cmp(u, v);
    if (w) return w > 0;
    return u < v;
}
void dfs(int u, int fa)
{
    for (int v : g[u]) if (v != fa)
        son[u].pb(v), dfs(v, u);
}
void Dfs(int u)
{
    md[u] = 1; for (int v : son[u]) Dfs(v), md[u] = max(md[u], md[v] + 1);
    sort(son[u].begin(), son[u].end(), cmp2);
}
vector <int> all;
vector <pair <pii, int>> qry[N];
int root;
int ans[N];
il void insert(vector <int>& x, int u)
{
    int l = 0, r = (int)x.size() - 1, mid, pos = r + 1;
    while (l <= r)
    {
        mid = l + r >> 1;
        if (cmp2(u, x[mid])) pos = mid, r = mid - 1;
        else l = mid + 1; 
    }
    x.insert(x.begin() + pos, u);
}
il void erase(vector <int>& x, int u)
{
    int l = 0, r = (int)x.size() - 1, mid;
    while (l <= r)
    {
        mid = l + r >> 1;
        if (u == x[mid]) return x.erase(x.begin() + mid), void();
        else if (cmp2(u, x[mid])) r = mid - 1;
        else l = mid + 1; 
    }
}
void DFS(int u, int fa)
{
    if (fa)
    {
        erase(all, u); erase(all, fa); erase(son[fa], u);
        md[fa] = md[u] = 1; 
        for (int v : son[fa]) md[fa] = max(md[fa], md[v] + 1);
        insert(son[u], fa); md[u] = max(md[u], md[fa] + 1);
        insert(all, u); insert(all, fa);
    }
    for (pair <pii, int> o : qry[u])
    {
        int v = o.fi.fi, r = o.fi.se, id = o.se;
        ans[id] = cmp(v, all[r-1]) >= 0;
    }
    for (int v : son[u]) if (v != fa) DFS(v, u);
    if (fa)
    {
        erase(all, u); erase(all, fa); erase(son[u], fa);
        md[fa] = md[u] = 1; 
        for (int v : son[u]) md[u] = max(md[u], md[v] + 1);
        insert(son[fa], u); md[fa] = max(md[fa], md[u] + 1);
        insert(all, u); insert(all, fa);
    }
}
int F(int u, int v)
{
    if (u == rt) return v == u ? 1 : 2;
    return (v == u ? 1 : (v == rt ? 2 : 3));
}
int de[N];
void dddd(int u, int f)
{
    FA[u] = f; de[u] = de[f] + 1;
    for (int v : g[u]) if (v != f) dddd(v, u);
}
int main()
{
    freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> ID >> n;
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, g[u].pb(v), g[v].pb(u);
    if (ID == 1)
    {
        rt = 1;
        for (int i = 1; i <= n; i++) if (g[i].size() > g[rt].size()) rt = i;
        cin >> q;
        while (q--)
        {
            int u, v, x, y, r, w = 0; 
            cin >> u >> v >> x >> y >> r; 
            if (u == v) cout << "1\n";
            else
            {
                vector <int> S, T;
                if (!x) S = {u};
                else 
                {
                    S = {u, v};
                    if (u != rt && v != rt) S.pb(rt);
                }
                if (!y) T = {v};
                else 
                {
                    T = {u, v};
                    if (u != rt && v != rt) T.pb(rt);
                }
                for (int a : S) for (int b : T) w += F(a, b) <= r;
                cout << w << "\n";
            }
        }
        return 0;
    }
    if (ID == 2)
    { 
        cin >> q; dddd(1, 0);
        while (q--)
        {
            int u, v, x, y, r, w = 0; 
            cin >> u >> v >> x >> y >> r; 
            if (!x && !y && u != v) cout << "0\n";
            else if (!x || !y) cout << "1\n";
            else
            {
                int uu = u, vv = v, ll = 0;
                if (de[uu] < de[vv]) swap(uu, vv);
                while (de[uu] > de[vv]) uu = FA[uu];
                while (uu != vv) uu = FA[uu], vv = FA[vv];
                cout << de[u] + de[v] - 2 * de[uu] + 1 << "\n";
            }
        }
        return 0;
    } 
    dfs(1, 0); Dfs(1); for (int i = 1; i <= n; i++) all.pb(i); sort(all.begin(), all.end(), cmp2);
    cin >> q;
    for (int _ = 1; _ <= q; _++)
    {
        int u, v, x, y, r;
        cin >> u >> v >> x >> y >> r;
        qry[u].pb({{v, r}, _});
    }
    DFS(1, 0);
    for (int _ = 1; _ <= q; _++) cout << ans[_] << "\n";
    return 0;
}