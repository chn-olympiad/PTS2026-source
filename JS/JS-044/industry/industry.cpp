#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using pii = pair<int, int>;
using arr = array<int, 3>;
constexpr int maxn = 100000 + 10;
vector<int> e[maxn];
int dfn[maxn], ed[maxn], cnt;
int mx[maxn], dep[maxn];
int ac[20][maxn], st[20][maxn];
void dfs1(int u, int fa)
{
    ac[0][u] = fa;
    for (int i=1;i<20;++i)
        ac[i][u] = ac[i - 1][ac[i - 1][u]];
    dfn[u] = ++cnt;
    st[0][dfn[u]] = u;
    dep[u] = dep[fa] + 1;
    for (int v : e[u])
    {
        if (v == fa) continue;
        dfs1(v, u);
        mx[u] = max(mx[u], mx[v]);
    }
    ++mx[u];
    ed[u] = cnt;
}
#define get(u, v) ((dep[u] < dep[v]) ? (u) : (v))
int lca(int u, int v)
{
    if (u == v) return u;
    u = dfn[u];
    v = dfn[v];
    if (u > v) swap(u, v);
    int k = 31 ^ __builtin_clz(v - u);
    return ac[0][get(st[k][u + 1], st[k][v - (1 << k) + 1])];
}
int kth(int u, int k)
{
    for (int i=19;i>=0;--i)
        if (k >> i & 1) u = ac[i][u];
    return u;
}
int ml[maxn];
using pii = pair<int, int>;
void dfs2(int u, int fa)
{
    pii x(ml[u], u), y(0, 0);
    for (int v : e[u])
    {
        if (v == fa) continue;
        pii z(mx[v], v);
        if (z > x) y = x, x = z;
        else if (z > y) y = z;
    }
    for (int v : e[u])
    {
        if (v == fa) continue;
        if (v == x.second) ml[v] = y.first + 1;
        else ml[v] = x.first + 1;
        dfs2(v, u);
    }
}
namespace bit
{
    int t[maxn << 1];
    #define lowbit(x) ((x) &- (x))
    void add(int x, int y)
    {
        for (; x; x -= lowbit(x)) t[x] += y;
    }
    int ask(int x)
    {
        int y = 0;
        for (; x < (maxn << 1); x += lowbit(x)) y += t[x];
        return y;
    }
}
vector<arr> q[maxn];
int rk[maxn][2];
i64 ans[maxn];
void dfs3(int u, int fa)
{
    if (u != 1)
    {
        bit::add(rk[u][0], -1);
        bit::add(rk[u][1], 1);
    }
    for (arr i : q[u])
    {
        int v = i[0], d = i[1], p = i[2];
        int id = 0;
        if (u == v) id = 1;
        else if (dfn[v] <= dfn[u] && ed[u] <= ed[v])
        {
            int w = kth(u, dep[u] - dep[v] - 1);
            id = bit::ask(rk[w][1] + 1) + 2;
        }
        else id = bit::ask(rk[v][0] + 1) + 2;
        ans[p] += id <= d;
    }
    for (int v : e[u])
    {
        if (v == fa) continue;
        dfs3(v, u);
    }
    if (u != 1)
    {
        bit::add(rk[u][0], 1);
        bit::add(rk[u][1], -1);
    }
}
int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c, n, m;
    cin >> c >> n;
    for (int i=1;i<n;++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    cin >> m;
    if (c == 1)
    {
        for (int i=1;i<=n;++i)
            if (e[i].size() == n - 1)
            {
                while (m--)
                {
                    int s, t, ox, oy, r;
                    cin >> s >> t >> ox >> oy >> r;
                    int ans = 0;
                    set<int> x; x.insert(s);
                    set<int> y; y.insert(t);
                    if (s != t)
                    {
                        if (ox)
                        {
                            x.insert(i);
                            x.insert(t);
                        }
                        if (oy)
                        {
                            y.insert(i);
                            y.insert(s);
                        }
                    }
                    for (int a : x)
                        for (int b : y)
                        {
                            int c;
                            if (a == b) c = 1;
                            else if (a == i) c = 2;
                            else if (b == i) c = 2;
                            else c = 3;
                            ans += c <= r;
                        }
                    cout << ans << '\n';
                }
                return 0;
            }
    }
    dfs1(1, 0);
    for (int i=1;i<20;++i)
        for (int j=1;j+(1<<i)-1<=n;++j)
            st[i][j] = get(st[i-1][j], st[i-1][j+(1<<i-1)]);
    if (c == 2)
    {
        while (m--)
        {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            int z = dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1;
            int ans;
            if (ox && oy) ans = z;
            else if (ox || oy || s == t) ans = 1;
            else ans = 0;
            cout << ans << '\n';
        }
    }
    dfs2(1, 0);
    vector<vector<int> > a(n + 5);
    for (int i=2;i<=n;++i)
    {
        a[mx[i]].emplace_back(i);
        a[ml[i]].emplace_back(-i);
    }
    int cnt = 0;
    for (int i=1;i<=n;++i)
    {
        if (a[i].size())
        {
            vector<pair<basic_string<int>, int> > b;
            for (int j : a[i])
            {
                basic_string<int> c;
                if (j > 0)
                {
                    for (int k : e[j])
                        if (ac[0][k] == j) c.push_back(rk[k][0]);
                }
                else
                {
                    for (int k : e[ac[0][-j]])
                        if (k != -j)
                            if (ac[0][k] == ac[0][-j]) c.push_back(rk[k][0]);
                    if (ac[0][-j] != 1) c.push_back(rk[ac[0][-j]][1]);
                }
                sort(c.begin(), c.end());
                reverse(c.begin(), c.end());
                b.emplace_back(make_pair(c, j));
            }
            sort(b.begin(), b.end());
            for (int k=0;k<b.size();++k)
            {
                if (!k || b[k].first != b[k - 1].first) ++cnt;
                int j = b[k].second;
                if (j > 0) rk[j][0] = cnt;
                else rk[-j][1] = cnt;
            }
        }
    }
    for (int i=2;i<=n;++i) bit::add(rk[i][0], 1);
    for (int i=1;i<=m;++i)
    {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (ox || oy)
        {
            vector<int> v;
            int x = s, y = t;
            while (!(dfn[x] <= dfn[y] && ed[y] <= ed[x]))
            {
                v.emplace_back(x);
                x = ac[0][x];
            }
            for (;; y = ac[0][y])
            {
                v.emplace_back(y);
                if (y == x) break;
            }
            if (ox && oy)
            {
                for (int j : v)
                    for (int k : v)
                        q[j].emplace_back(arr {k, r, i});
            }
            else if (ox)
            {
                for (int j : v) q[j].emplace_back(arr {t, r, i});
            }
            else if (oy)
            {
                for (int j : v) q[s].emplace_back(arr {j, r, i});
            }
        }
        else q[s].emplace_back(arr {t, r, i});
    }
    dfs3(1, 0);
    for (int i=1;i<=m;++i) cout << ans[i] << '\n';
    return 0;
}