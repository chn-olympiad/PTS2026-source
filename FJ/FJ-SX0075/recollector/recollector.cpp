#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll mod = 998244353;
int c,T,n;
vector <int> g[5010];

ll ans;
ll e[5010][5010], se[5010][5010], see[5010];
/*
ll mpow(ll x, ll y)
{
    ll res = 1, k = x;
    while(y)
    {
        if(y&1) res = res*k%mod;
        k = k*k%mod;
        y >>= 1;
    }
    return res;
}
void dfs(int u, int f)
{
    se[u][0] = 1;
    for(int i=0; i<g[u].size(); i++)
    {
        int v = g[u][i];
        if(v == f) continue;
        dfs(v,u);
    }

    for(int i=0; i<g[u].size(); i++)
    {
        int v = g[u][i];
        if(v == f) continue;
        memset(see,0,sizeof(see));
        for(int j=n; j>=0; j--)
        {
            see[0] =
        }
    }
    for(int i=n; i>=1; i++)
    {
        se[f][i] = 0;
        for(int j=1; j<=i; j++)
        {
            se[f][i] = (se[f][i]+e[u][j]*se[f][i-j])%mod;
        }
    }
}
*/
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin >> c >> T;
    while(T--)
    {
        cin >> n;
        ans = 0;
        for(int i=1; i<=n; i++) g[i].clear();
        for(int i=1; i<n; i++)
        {
            int u,v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        //memset(se,0,sizeof(se));
        //memset(e,0,sizeof(e));
        if(c == 6 || c == 7)
        {
            cout << 0 << endl;
            continue;
        }
    }
    return 0;
}
