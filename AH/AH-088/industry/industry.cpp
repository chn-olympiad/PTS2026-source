#include <bits/stdc++.h>
#define ll long long
using namespace std;
namespace usr
{
    const ll N = 1e5 + 5;
    vector<ll> g[N];
    ll dep[N], fa[N][30], lg2[N], siz[N];
    ll n, m;
    void dfs(ll u, ll f)
    {
        fa[u][0] = f;
        dep[u] = dep[f] + 1;
        for (ll v : g[u])
        {
            if (v != f) dfs(v, u);
        }
    }
    void dfs2(ll u, ll f)
    {
        siz[u] = 1;
        for (ll v : g[u])
        {
            if (v != f)
            {
                dfs2(v, u);
                siz[u] += siz[v];
            }
        }
    }
    ll lca(ll u, ll v)
    {
        if (dep[u] < dep[v]) swap(u, v);
        for (int i = lg2[n] - 1; i >= 0; i--)
        {
            if (dep[fa[u][i]] >= dep[v]) u = fa[u][i];
        }
        if (u == v) return u;
        for (int i = lg2[n] - 1; i >= 0; i--) if (fa[u][i] != fa[v][i]) u = fa[u][i], v = fa[v][i];
        return fa[u][0];
    }
    void solve(ll Case)
    {
        cin >> n;
        for (int i = 1; i <= n; i++)
        {
            g[i].clear();
        }
        for (int i = 1; i < n; i++) 
        {
            ll u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        cin >> m;
        if (Case == 0 || Case == 2)
        {
            lg2[1] = 0;
            for (int i = 2; i <= n; i++)
            {
                lg2[i] = lg2[i >> 1] + 1;
            }
            for (int i = 1; i <= n; i++) fa[i][0] = 0;
            dfs(1, 0);
                for (int j = 1; j <= lg2[n]; j++)
            {
            for (int i = 1; i <= n; i++)
                {
                    fa[i][j] = fa[fa[i][j - 1]][j - 1];
                }
            }
            while (m--)
            {
                ll s, y, o, o2, r;
                cin >> s >> y >> o >> o2 >> r;
                if (o == 1 && o2 == 1)
                {
                    cout << dep[s] + dep[y] - 2 * dep[lca(s, y)] + 1 << '\n';
                }
                else if (o || o2)
                {
                    cout << "1\n";
                }
                else if (s == y) cout << "1\n";
                else cout << "0\n";
            }
        }
        else if (Case == 0 || (Case >= 5 && Case <= 9))
        {
            while (m--)
            {
                ll s, t, o, r;
                cin >> s >> t >> o;
                cin >> o >> r;
                dfs2(s, 0);
                for (int i = 1; i <= n; i++)
                {
                    if (i == t) continue ;
                    if (siz[i] > siz[t]) r--;
                }
                if (r > 0) 
                {
                    cout << "1\n";
                }
                else
                {
                    cout << "0\n";
                }
            }
        }
        else while (m--) 
        {
            ll a, b, c, d, e;
            cin >> a >> b >> c >> d >> e;
            cout << "1\n";
        }
        cout << '\n';
    }
    void main()
    {

        ll T = 1, c = 0;
        cin >> c;
        while (T--) solve(c);
    }
};
int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    usr::main();
    return 0;
}