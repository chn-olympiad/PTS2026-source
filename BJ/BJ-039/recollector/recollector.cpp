//64pts, (100 4.5s)
#include <bits/stdc++.h>
#define int long long
using namespace std;
int c, t;
int n;
const int mod = 998244353;
inline int ksm(int x, int y)
{
    int res = 1;
    while (y)
    {
        if (y & 1)
            res = res * x % mod;
        x = x * x % mod, y >>= 1;
    }
    return res;
}
vector <int> ed[5005];
unordered_map <int, int> p[5005];
int gl[5005], tmp[5005], sum, sz[5005];
inline void src(int u, int fa, int cur, int pro)
{
    // printf("%lld %lld %lld\n", u, cur, pro);
    if (cur >= ed[u].size())
    {
        int fm = ksm(sum, mod - 2);
        for (int i = 0; i < ed[u].size(); i++)
        {
            // printf("--%lld %lld %lld %lld\n", ed[u][i], pro, tmp[i], fm);
            if (ed[u][i] == fa)
                continue;
            p[u][tmp[i] + 1] += pro * tmp[i] % mod * fm % mod;
            p[u][tmp[i] + 1] %= mod;
            gl[ed[u][i]] += pro * tmp[i] % mod * fm % mod;
            gl[ed[u][i]] %= mod;
        }
        return ;
    }
    if (ed[u][cur] == fa)
    {
        src(u, fa, cur + 1, pro);
        return ;
    }
    for (pair <int, int> pr : p[ed[u][cur]])
    {
        // tmp[cur] = pr.second;
        tmp[cur] = pr.first;
        sum += pr.first;
        src(u, fa, cur + 1, pro * pr.second % mod);
        sum -= pr.first;
    }
}
inline void dfs(int u, int fa)
{
    sz[u] = 1;
    if (ed[u].size() == 1 && fa != 0)
    {
        p[u][1] = 1;
        return ;
    }
    for (int v : ed[u])
    {
        if (v == fa)
            continue;
        dfs(v, u);
        sz[u] += sz[v];
    }
    src(u, fa, 0, 1);
}
int res = 0;
inline void getans(int u, int fa, int cc)
{
    if (fa != 0)
        res += (cc * gl[u] % mod + (cc + 1) * ((1 - gl[u] + mod) % mod) % mod) % mod;
    res %= mod;
    for (int v : ed[u])
    {
        if (v == fa)
            continue;
        getans(v, u, fa == 0 ? 0 : (cc * gl[u] % mod + (cc + 1) * ((1 - gl[u] + mod) % mod) % mod) % mod);
    }
}
signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    scanf("%lld %lld", &c, &t);
    while (t--)
    {
        scanf("%lld", &n);
        for (int i = 1; i < n; i++)
        {
            int u, v;
            scanf("%lld %lld", &u, &v);
            ed[u].emplace_back(v);
            ed[v].emplace_back(u);
        }
        dfs(1, 0);
        res = 0;
        getans(1, 0, 0);
        printf("%lld\n", res);
        for (int i = 1; i <= n; i++)
        {
            // printf("%lld\n", i);
            // for (auto pr : p[i])
            // {
            //     printf("%lld %lld\n", pr.first, pr.second);
            // }
            ed[i].clear(), p[i].clear(), gl[i] = 0;
        }
        // puts("");
    }
    return 0;
}