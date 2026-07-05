#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll N = 5010, mod = 998244353;
ll n, c, ret, mi = (ll)1e12, sz[N], flag[N], len[N]; vector<ll> g[N];
ll qpow(ll a, ll b, ll ret = 1) { while (b) { if (b&1) ret *= a, ret %= mod; a *= a, a %= mod, b >>= 1; } return ret; }
void mul(ll &x, ll y) { x *= y, x %= mod; }
void dfs1(ll u, ll fa)
{
    sz[u] = 1;
    for (auto v : g[u])
        if (v != fa) dfs1(v, u), sz[u] += sz[v];
}
ll dfs(ll u, ll fa)
{
    if (!mi) return 0;
    if (g[u].size() == 1 && fa) return len[u] = 1, 1;
    ll cnt = 0;
    for (auto v : g[u])
        if (v != fa) cnt += flag[v];
    if (cnt != 1) return mi = 0, 0;
    ll sum = 1; cnt = 0;
    for (auto v : g[u])
        if (v != fa) { mul(sum, dfs(v, u)), cnt += len[v]; if (flag[v]) len[u] = len[v]+1; }
    mul(sum, (len[u]-1+mod)%mod * qpow(cnt, mod-2) % mod);
    return sum;
}
void calc(ll dep, ll cnt)
{
    if (dep == n)
    {
        mi = (ll)1e12;
        for (ll i = 1; i <= n; i++) len[i] = 0;
        ret += min(mi, dfs(1, 0)) * cnt % mod, ret %= mod; return ;
    }
    flag[dep+1] = 1, calc(dep + 1, cnt);
    flag[dep+1] = 0, calc(dep + 1, cnt + sz[dep+1]);
}
void solve()
{
    scanf("%lld", &n); if (n == 1) return puts("0"), void();
    for (ll i = 1; i <= n; i++) g[i].clear();
    for (ll i = 1, x, y; i < n; i++) scanf("%lld%lld", &x, &y), g[x].push_back(y), g[y].push_back(x);
    dfs1(1, 0);
    if (c <= 5) { ret = 0, calc(1, 0), printf("%lld\n", ret); return ; }
    if (c <= 7) { puts("0"); return ; }
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ll T = 1; scanf("%lld%lld", &c, &T);
    while (T--) solve();
    return 0;
}
