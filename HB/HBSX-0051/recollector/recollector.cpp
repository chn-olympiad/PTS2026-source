#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 5010,mod = 998244353;
ll qpow(ll a,int b)
{
    ll ret=1;
    while(b)
    {
        if(b&1) ret = ret*a % mod;
        a = a*a % mod;
        b >>= 1;
    }
    return ret;
}
int cid,T;
int n;
vector<int> e[N];
int dep[N],siz[N];
ll inv[N];
ll p[N][N],P[N];
ll g[N],g1[N];
inline void dfs(int u,int f)
{
    siz[u] = 1;
    vector<int> X;
    for(int v:e[u])
    {
        if(v == f) continue;
        dep[v] = dep[u] + 1;
        dfs(v,u);
        siz[u] += siz[v];
        X.push_back(v);
    }
    if(X.empty())
    {
        p[u][1] = 1;
        return;
    }
    for(int v:X)
    {
        memset(g,0,sizeof(g));
        g[0] = 1;
        for(int v1:X)
        {
            if(v1 == v) continue;
            memcpy(g1,g,sizeof(g1));
            memset(g,0,sizeof(g));
            vector<int> A,B;
            for(int x=0;x<=n;x++)
            {
                if(g1[x]) A.push_back(x);
            }
            for(int y=1;y<=n;y++)
            {
                if(p[v1][y]) B.push_back(y);
            }
            for(int x:A)
            {
                for(int y:B)
                {
                    if(x+y > n) break;
                    g[x+y] = (g[x+y] + g1[x] * p[v1][y] % mod) % mod;
                }
            }
        }
        vector<int> X,Y;
        for(int x=0;x<=n;x++)
        {
            if(p[v][x]) X.push_back(x);
        }
        for(int y=0;y<=n;y++)
        {
            if(g[y] != 0) Y.push_back(y);
        }
        for(int x:X)
        {
            for(int y:Y)
            {
                if(x+y > n) break;
                ll add = p[v][x] * g[y] % mod * x % mod * inv[x+y] % mod;
                p[u][x+1] = (p[u][x+1] + add) % mod;
                P[v] = (P[v] + add) % mod;
            }
        }
    }
}

inline void solve()
{
    cin >> n;
    for(int i=1,u,v;i<n;i++)
    {
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,0);
    ll ans = 0;
    for(int i=1;i<=n;i++)
    {
        ans += dep[i];
    }
    for(int i=2;i<=n;i++)
    {
        ans = (ans - (siz[i] * P[i] % mod) + mod) % mod;
    }
    cout << ans << '\n';
}
void init()
{
    for(int i=1;i<=n;i++)
    {
        vector<int>().swap(e[i]);
    }
    memset(p,0,sizeof(p));
    memset(P,0,sizeof(P));
}

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=5000;i++)
    {
        inv[i] = qpow(i,mod-2);
    }
    cin >> cid >> T;
    while(T--)
    {
        solve();
        init();
    }
}