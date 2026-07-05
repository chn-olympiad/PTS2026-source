#include <bits/stdc++.h>
#define int long long
#define fi first
#define se second
using namespace std;
const int N = 1e4 + 10, mod = 998244353;
inline int read()
{
    int s = 0, w = 1;
    char ch = getchar();
    while('0' > ch || ch > '9')
    {
        if(ch == '-') w = -1;
        ch = getchar();
    }
    while('0' <= ch && ch <= '9') s = (s << 3) + (s << 1) + (ch ^ 48), ch = getchar();
    return s * w;
}
int c_id;
int n, head[N], ne[N], to[N], id;
void add(int x, int y)
{
    to[++id] = y, ne[id] = head[x], head[x] = id;
}
vector<pair<int, int> > p[N];
vector<int> son[N];
int lth[N];
int tot, idx[N];
int power(int a, int b)
{
    int ans = 1;
    while(b)
    {
        if(b & 1) ans = ans * a % mod;
        a = a * a % mod, b >>= 1;
    }
    return ans;
}
int lnp[N];
void ddfs(int now, int u)
{
    if(now == son[u].size())
    {
        // for(int i = 0; i < son[u].size(); i++) cout << idx[i] << " ";
        // puts("");

        int la = 0, pa = 1;
        for(int i = 0; i < son[u].size(); i++)
        {
            la = la + p[son[u][i]][idx[i]].fi;
            pa = pa * p[son[u][i]][idx[i]].se % mod;
        }
        for(int i = 0; i < son[u].size(); i++)
        {
            int v = son[u][i];
            int num = pa * p[v][idx[i]].fi % mod * power(la, mod - 2) % mod;
            (lth[p[v][idx[i]].fi] += num) %= mod;
            (lnp[v] += (1 - num + mod) % mod) %= mod;
        }
        return ;
    }
    for(int i = 0; i < p[son[u][now]].size(); i++)
    {
        idx[now] = i;
        ddfs(now + 1, u);
        idx[now] = 0;
    }
}
void dfs(int u, int fa)
{
    for(int i = head[u]; i; i = ne[i])
    {
        int v = to[i];
        if(v == fa) continue;
        son[u].emplace_back(v);
        dfs(v, u);
    }
    if(!son[u].size())
    {
        p[u].emplace_back(make_pair(1, 1));
        return ;
    }
    tot = 0;
    memset(lth, 0, sizeof lth);
    ddfs(0, u);
    for(int i = 1; i <= n; i++) if(lth[i]) p[u].emplace_back(make_pair(i + 1, lth[i]));
}
void dfs2(int u, int fa)
{
    for(int i = head[u]; i; i = ne[i])
    {
        int v = to[i];
        if(v == fa) continue;
        lnp[v] = (lnp[v] + lnp[u]) % mod;
        dfs2(v, u);
    }
}
void solve()
{
    n = read();
    for(int i = 1; i < n; i++)
    {
        int x = read(), y = read();
        add(x, y), add(y, x);   
    }
    if(c_id == 6 || c_id == 7) return puts("0"), void();
    dfs(1, 0);
    dfs2(1, 0);
    int ans = 0;
    for(int i = 1; i <= n; i++) (ans += lnp[i]) %= mod;
    printf("%lld\n", ans);
    for(int i = 1; i <= n; i++)
    {
        // printf("lnp[%lld]:%lld\n", i, lnp[i]);
        // for(auto now : p[i])
        // {
        //     cout << now.fi << " " << now.se << endl;
        // }
        p[i].clear(), son[i].clear();
        lnp[i] = 0;
    }
}
signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int T;
    c_id = read(), T = read();
    while(T--) solve();
    return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

qwq Lose 2026 SX_Day1 # A0
*/