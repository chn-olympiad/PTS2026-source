#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 5e3 + 1;
const int mod = 998244353;
vector<int> g[N];
int id, T, n, sz[N], zs[N];
ll qpow(ll x, ll y)
{
    ll res = 1;
    while(y)
    {
        if(y & 1) res = res * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return res;
}
void dfssz(int u, int fa)
{
    sz[u] = 1;
    for(auto v : g[u])
    {
        if(v != fa)
        {
            dfssz(v, u);
            sz[u] += sz[v];
        }
    }
    return;
}
void dfszs(int u, int fa)
{
    int maxn = 0;
    for(auto v : g[u])
    {
        if(v != fa)
        {
            dfszs(v, u);
            if(sz[v] > sz[maxn]) maxn = v;
        }
    }
    if(maxn == 0) return;
    int tot = 0;
    for(auto v : g[u])
    {
        if(sz[v] == sz[maxn] && v != fa) tot++;
    }
    if(tot > 1) return;
    zs[u] = maxn;
    return;
}
bool checkl()
{
    for(int i = 1; i < n; i++)
    {
        if(zs[i] != i + 1) return 0;
    }
    return 1;
}
void solve()
{
    cin >> n;
    for(int i = 1; i <= n; i++) 
    {
        sz[i] = 0;
        zs[i] = -1;
        g[i].clear();
    }
    for(int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfssz(1, 0);
    dfszs(1, 0);
    if(checkl())
    {
        cout << "0\n";
        return;
    }

    return;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> id >> T;
    while(T--) solve();
    return 0;
}