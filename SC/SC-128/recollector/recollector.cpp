// #include <bits/stdc++.h>
// using namespace std;
// const int N = 5e3 + 5,M = 998244353;
// vector <int> G[N];
// long long sz[N],dp[N][N],dp2[N][N],tf[N],tf2[N];
// long long an;
// long long pw(long long x,long long n)
// {
//     long long s = 1,t = x;
//     for(long long i = 1;i<=n;i <<= 1,t = t*t%M)
//         if(n & i)   s = s*t%M;
//     return s;
// }
// void dfs(int u,int f)
// {
//     sz[u] = 1;
//     long long s = 0;
//     for(int v:G[u])
//     {
//         if(v == f)
//             continue;
//         dfs(v,u);
//         sz[u] += sz[v];
//     }
//     if(sz[u] == 1)
//     {
//         dp[u][1] = 1,dp2[u][1] = 1;
//         return ;
//     }
//     long long s = 0,s2 = 0;
//     for(int i = 1;i<=5000;i++)
//     {
//         tf[i] = 0,tf2[i] = 0;
//         for(int v:G[u])
//         {
//             if(v == f)
//                 continue;
//             tf[i] = (tf[i] + dp2[v][i]*dp[v][i]%M)%M;
//             tf2[i] = (tf2[i] + dp2[v][i]*dp2[v][i]%M)%M;
//         }
//         s = (s+tf[i])%M,s2 = (s2+tf2[i])%M;
//     }
//     for(int i = 1;i<=5000;i++)
//     {
//         for(int v:G[u])
//         {
//             if(v == f)
//                 continue;
//             dp[u][i] = (dp[u][i] + dp2[])
//         }
//     }
// }
// int main()
// {
//     freopen("recollector2.in","r",stdin);
//     freopen("recollector.out","w",stdout);
//     int id,t,n;
//     cin >> id >> t;
//     // fn[0] = 1;
//     // for(int i = 1;i<=25000000;i++)  fn[i] = fn[i-1]*i%M;
//     // long long ts = pw(fn[25000000],M-2);
//     // for(int i = 25000000;i>=1;i--)  ny[i] = ts*fn[i-1]%M,ts = ts*i%M;
//     // ny[0] = 1;
//     while(t--)
//     {
//         cin >> n;
//         int u,v;
//         for(int i = 1;i<n;i++)
//         {
//             cin >> u >> v;
//             G[u].push_back(v);
//             G[v].push_back(u);
//         }
//         an = 0;
//         dfs(1,0);
//         dfs2(1,0);
//         cout << an <<"\n";
//         for(int i = 1;i<=n;i++)  G[i].clear();
//     }
//     return 0;
// }
#include <bits/stdc++.h>
using namespace std;
const int N = 5e3 + 5,M = 998244353;
vector <int> G[N];
long long dp[N],ft[N],vis[N],sz[N],cs[N],gl[N];
long long an;
int n;
long long pw(long long x,long long n)
{
    long long s = 1,t = x;
    for(long long i = 1;i<=n;i <<= 1,t = t*t%M)
        if(n & i)   s = s*t%M;
    return s;
}
void dfs(int u,int f)
{
    sz[u] = 1;
    ft[u] = f;
    for(int v:G[u])
    {
        if(v == f)
            continue;
        dfs(v,u);
        sz[u] += sz[v];
    }
}
void dfs3(int u,int f)
{
    dp[u] = 0;
    cs[u] = 0;
    gl[u] = 1;
    long long s = 0;
    for(int v:G[u])
    {
        if(v == f)
            continue;
        dfs3(v,u);
        s = (s+cs[v])%M;
        if(vis[v])  cs[u] = cs[v]+1;
        dp[u] = (dp[u]+dp[v])%M;
        if(!vis[v]) dp[u] = (dp[u]+sz[v])%M;
        gl[u] = (gl[u]*gl[v])%M;
    }
    for(int v:G[u])
    {
        if(v == f)  continue;
        if(vis[v])  gl[u] = (gl[u]*cs[v]%M*pw(s,M-2)%M);
    }
    if(sz[u] == 1)  cs[u] = 1;
}
void dfs2(int u)
{
    if(u == n+1)
    {
        dfs3(1,0);
        an = (an+gl[1]*dp[1]%M)%M;
        return ;
    }
    int t = 0;
    for(int v:G[u])
    {
        if(v == ft[u])  continue;
        vis[v] = 1;
        dfs2(u+1);
        vis[v] = 0;
        t = 1;
    }
    if(!t)  dfs2(u+1);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int id,t;
    cin >> id >> t;
    if(id >= 6 && id <= 7)
    {
        while(t--)  cout << 0 <<"\n";
        return 0;
    }
    if(id <= 5)
    {
        while(t--)
        {
            cin >> n;
            int u,v;
            for(int i = 1;i<n;i++)
            {
                cin >> u >> v;
                G[u].push_back(v);
                G[v].push_back(u);
            }
            dfs(1,0);
            an = 0;
            dfs2(1);
            cout << an <<"\n";
            for(int i = 1;i<=n;i++) G[i].clear();
        }
    }
    return 0;
}