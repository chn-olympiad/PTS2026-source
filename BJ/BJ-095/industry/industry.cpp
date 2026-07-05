#include<bits/stdc++.h>
#define eb emplace_back
#define rep(i, l, r) for(int i = (l), i##KON = (r); i <= i##KON; ++i)
#define per(i, l, r) for(int i = (l), i##KON = (r); i >= i##KON; --i)
using namespace std;
constexpr int N{100005};
int tid, n, m;
vector<int> e[N];
namespace BF
{
    int dfn[2005], ed[2005], rev[2005], vc, f[2005][2005], rk[N];
    vector<int> v[N];
    void dfs(int u, int fa)
    {
        rev[dfn[u] = ++vc] = u;
        for(int v : e[u]) if(v != fa)
            dfs(v, u);
        ed[u] = vc;
    }
    bool operator<(const vector<int>& x, const vector<int>& y)
    {
        rep(i, 0, min<int>(x.size(), y.size()) - 1) if(rk[x[i]] != rk[y[i]])
            return rk[x[i]] < rk[y[i]];
        return x.size() < y.size();
    }
    void main()
    {
        rep(x, 1, n)
        {
            vc = 0;
            dfs(x, 0);
            per(icc, vc, 1)
            {
                int y = rev[icc];
                v[y].clear();
                rk[y] = 0;
                for(int u : e[y]) if(dfn[u] > dfn[y])
                    v[y].eb(u);
                sort(v[y].begin(), v[y].end(), [](int x, int y){return rk[x] > rk[y];});
                if(e[y].empty())
                    rk[y] = 1;
                else
                {
                    bool fg = 1;
                    rep(j, icc + 1, n)
                    {
                        int u = rev[j];
                        if(v[u] < v[y])
                            rk[y] = max(rk[y], rk[u] + 1);
                        else if(!(v[y] < v[u]))
                        {
                            rk[y] = rk[u];
                            fg = 0;
                            break;
                        }
                    }
                    if(fg) rep(j, icc + 1, n) if(rk[rev[j]] >= rk[y])
                        ++rk[rev[j]];
                }
            }
            rep(y, 1, n)
            {
                f[x][y] = 1;
                rep(i, 1, n)
                    f[x][y] += rk[i] > rk[y];
            }
        }
        //rep(x,1,n)rep(y,1,n)cout<<f[x][y]<<" \n"[y==n];
        rep(q, 1, m)
        {
            int s, t, x, y, r;
            cin >> s >> t >> x >> y >> r;
            cout << (f[s][t] <= r) << '\n';
        }
    }
}
struct kon
{
    int dep[N], dfn[N], st[20][N], vc;
    void dfs(int u, int fa)
    {
        st[0][dfn[u] = ++vc] = fa;
        dep[u] = dep[fa] + 1;
        for(int v : e[u]) if(v != fa)
            dfs(v, u);
    }
    int Min(int u, int v)
    {
        return dfn[u] < dfn[v] ? u : v;
    }
    void init()
    {
        dfs(1, 0);
        rep(i, 1, 19) rep(j, 1, vc - (1 << i) + 1)
            st[i][j] = Min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
    }
    int lca(int u, int v)
    {
        if(u == v)
            return u;
        if(dfn[u] > dfn[v])
            swap(u, v);
        int l = dfn[u] + 1, r = dfn[v], k = __lg(r - l + 1);
        return Min(st[k][l], st[k][r - (1 << k) + 1]);
    }
    int operator()(int u, int v)
    {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }
} dis;
int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> tid >> n;
    rep(i, 2, n)
    {
        int u, v;
        cin >> u >> v;
        e[u].eb(v);
        e[v].eb(u);
    }
    cin >> m;
    if(n <= 10)
        BF::main();
    else
    {
        dis.init();
        rep(q, 1, m)
        {//assert(0);
            int s, t, x, y, r;
            cin >> s >> t >> x >> y >> r;
            if(r == 1)
                cout << (x != y ? 1 : x ? dis(s, t) + 1 : s == t) << '\n';
        }
    }
    return 0;
}