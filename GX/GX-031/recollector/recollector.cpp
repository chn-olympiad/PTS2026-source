#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 5000;
const ll mod = 998244353;
int c, t; int n;
vector<int> adj[N + 5];
ll fpow(ll a, ll b)
{
    ll res = 1;
    while (b)
    {
        if (b & 1) { res = res * a % mod; }
        a = a * a % mod; b >>= 1;
    }
    return res;
}
ll inv(ll a) { return fpow(a, mod - 2); }
ll p[N + 5], elen[N + 5], eedge[N + 5];
ll ans;
void dfs(int u, int f)
{
    ll E = 1, all = 0;
    for (int v : adj[u])
    {
        if (v == f) { continue; }
        dfs(v, u);
        all += elen[v];
    }
    all %= mod;
    for (int v : adj[u])
    {
        if (v == f) { continue; }
        p[v] = elen[v] * inv(all) % mod;
        //cout << "p[" << v << "] = " << p[v] << '\n';
    }
    for (int v : adj[u])
    {
        if (v == f) { continue; }
        E += p[v] * elen[v];
    }
    E %= mod; elen[u] = E;
    //cout << "Elen[" << u << "] = " << E << '\n';
}
void dfs2(int u, int f)
{
    for (int v : adj[u])
    {
        if (v == f) { continue; }
        eedge[v] = (eedge[u] + 1 - p[v] + mod) % mod;
        ans += eedge[v];
        dfs2(v, u);
    }
}
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> t; ++t;
    while (--t)
    {
        ans = 0;
        cin >> n;
        for (int i = 1; i <= n; ++i)
        {
            adj[i].clear();
        }
        for (int i = 1; i < n; ++i)
        {
            int u, v; cin >> u >> v;
            adj[u].push_back(v); adj[v].push_back(u);
        }
        dfs(1, 0);
        eedge[1] = 0;
        dfs2(1, 0);
        ans %= mod;
        cout << ans << '\n';
    }
    return 0;
}
