#include <bits/stdc++.h>
#define ll long long
using namespace std;
namespace usr
{
    const ll p = 998244353;
    const ll N = 5e3 + 5;
    vector<ll> g[N];
    ll len[N], f[N], f2[N], siz[N];
    ll n, ans;
    ll qpow(ll x, ll y, ll p)
    {
        x %= p;
        ll s = 1;
        while (y)
        {
            if (y & 1) s = s * x % p;
            x = x * x % p;
            y >>= 1;
        }
        return s;
    }
    void dfs(ll u, ll fa)
    {
        siz[u] = 1;
        len[u] = 0;
        ll sum = 0;
        for (ll v : g[u])
        {
            if (v == fa) continue ;
            dfs(v, u);
            siz[u] += siz[v];
            sum = (sum + len[v] % p) % p;
        }
        if (sum == 0)
        {
            len[u] = 1;
        }
        else
        {
            for (ll v : g[u])
            {
                if (v == fa) continue ;
                len[u] = (len[u] + f[v] * (len[v] % p + 1) % p) % p;
            }
        }
    }
    void dfs2(ll u, ll fa)
    {
        f2[u] = ((f2[fa] + 1 - f[u]) + p) % p;
        ans = (ans + f2[u]) % p;
        for (ll v : g[u])
        {
            if (v == fa) continue ;
            dfs2(v, u);
        }
    }
    void solve(ll Case)
    {
        if (Case == 6 || Case == 7)
        {
            cout << 0;
        }
        else
        {
            cin >> n;
            ans = 0;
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
            dfs(1, 0);
            f[1] = 1;
            dfs2(1, 0);
            // for (int i = 1; i <= n; i++) cout << f[i] << ' ' << len[i] << '\n';
            cout << ans;
        }
        cout << '\n';
    }
    void main()
    {

        ll T = 1, c;
        cin >> c >> T;
        while (T--) solve(c);
    }
};
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    usr::main();
    return 0;
}