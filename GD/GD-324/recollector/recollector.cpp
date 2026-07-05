#include <algorithm>
#include <cstdio>
#include <iostream>
#define MAXN 5003
#define MOD 998244353
using namespace std;
using ulli = unsigned long long;

struct Edge
{
    int to, nxt;
} edges[MAXN << 1];
int cnt, head[MAXN], siz[MAXN];
ulli dp[MAXN], ans;

inline void add_edge(const int &from, const int &to)
{
    edges[++cnt] = {to, head[from]}, head[from] = cnt;
}
inline ulli inv(ulli val)
{
    unsigned int pwr = MOD - 2;
    ulli rv = 1;
    while (pwr)
    {
        if (pwr & 1)
            rv = rv * val % MOD;
        val = val * val % MOD;
        pwr >>= 1;
    }
    return rv;
}

void dfs(const int &u, const int &fa)
{
    siz[u] = 1;
    ulli dpsm = 0, dpsqr = 0;
    for (int i = head[u], to; i; i = edges[i].nxt)
    {
        to = edges[i].to;
        if (to == fa)
            continue;
        dfs(to, u);
        siz[u] += siz[to];
        dpsm += dp[to], dpsqr = (dpsqr + dp[to] * dp[to]) % MOD;
    }
    dpsm = inv(dpsm % MOD);
    dp[u] = (dpsqr * dpsm + 1) % MOD;
    for (int i = head[u], to; i; i = edges[i].nxt)
    {
        to = edges[i].to;
        if (to == fa)
            continue;
        ans += (MOD + 1 - dp[to] * dpsm % MOD) * siz[to];
    }
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int n, t, u, v;
    cin >> n >> t;
    while (t--)
    {
        cin >> n;
        cnt = 0, fill(head + 1, head + n + 1, 0);
        for (int i = 1; i < n; ++i)
            cin >> u >> v, add_edge(u, v), add_edge(v, u);
        ans = 0, dfs(1, 0);
        cout << ans % MOD << '\n';
    }
    return 0;
}
