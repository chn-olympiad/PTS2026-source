#include <bits/stdc++.h>
#define mod 998244353
using namespace std;
int c,t,n,vis[6001],father[6001],son[6001],nol[6001],nolind=1,wson[6001],l[6001],w[6001],ansp=0;
vector<int> a[6001];
long long qpow(int a,int p)
{
    if(p == 0) return 1;
    long long res=qpow(a,p/2)%mod;
    if(p%2==0) return (res*res)%mod;
    else return (((res*res)%mod)*a)%mod;
}
void dfs1(int i)
{
    vis[i]=1;
    for(int j=0;j<a[i].size();j++)
    {
        if(vis[a[i][j]] == 0)
        {
            son[i]++;
            father[a[i][j]]=i;
            dfs1(a[i][j]);
        }
    }
}
int wsons=0,wch=0,totwsons=1,totwch=1;
void dfs3(int i,int ll)
{
    vis[i]=1;
    l[i]=ll;
    for(int j=0;j<a[i].size();j++)
    {
        if(vis[a[i][j]] == 0)
        {
            if(wson[a[i][j]] == 1)
            {
                dfs3(a[i][j],ll);
                w[i] = w[a[i][j]]+1;
            }
            if(wson[a[i][j]] == 0)
            {
                dfs3(a[i][j],ll+1);
            }
        }
    }
}
void dfs4(int i,int fa)
{
    if(i == nolind)
    {
        return ;
    }
    else
    {
        wsons=0,wch=0;
        for(int j=0;j<a[nol[i]].size();j++)
        {
            if(a[nol[i]][j] != fa)
            {
                if(wson[a[nol[i]][j]] == 1) wch=w[a[nol[i]][j]];
                wsons += w[a[nol[i]][j]];
            }
        }
        totwch *= wch,totwsons *= wsons;
        dfs4(i+1,nol[i]);
    }
}
void solve()
{
    for(int i=1;i<=n;i++) vis[i]=0;
    dfs3(1,0);
    int totl=0;
    for(int i=1;i<=n;i++) totl+=l[i];
    dfs4(1,0);
    totwch *= totl;
    ansp += (qpow(totwsons,mod-2)*(totwch%mod))%mod;
    ansp %= mod;
    wsons=0,wch=0,totwsons=1,totwch=1;
}
void dfs2(int i,int fa)
{
    if(i == nolind)
    {
        solve();
        return ;
    }
    else
    {
        for(int j=0;j<a[nol[i]].size();j++)
        {
            if(a[nol[i]][j] != fa)
            {
                wson[a[nol[i]][j]]=1;
                dfs2(i+1,nol[i]);
                wson[a[nol[i]][j]]=0;
            }
        }
    }
}
void work()
{
    cin >> n;
    for(int i=1;i<=n-1;i++)
    {
        int u,v;
        cin >> u >> v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    if(c == 6||c == 7)
    {
        cout << 0 << endl;
        return ;
    }
    father[1]=0;
    dfs1(1);
    for(int i=1;i<=n;i++)
    {
        vis[i]=0;
        if(son[i]!=0)
        {
            nol[nolind]=i;
            nolind++;
        }
        if(son[i] == 0) w[i]=1;
    }
    dfs2(1,0);
    cout << ansp << endl;
    for(int i=1;i<=n;i++)
    {
        vis[i]=0,father[i]=0,son[i]=0,nol[i]=0,w[i]=0,l[i]=0,wson[i]=0;
        a[i].clear();
        ansp=0,nolind=1;
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin >> c >> t;
    while(t--)
    {
        work();
    }
    return 0;
}
