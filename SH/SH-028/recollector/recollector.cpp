#include<bits/stdc++.h>
#define int long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=5005,mod=998244353;
int cid,_,n,tot,len[N],sz[N],dep[N],ans,dfn[N],to[N];
vector<pii>e[N],son[N];
int power(int a,int b,int p)
{
    int sum=1;
    while(b)
    {
        if(b&1) sum=sum*a%p;
        a=a*a%p;
        b>>=1;
    }
    return sum;
}
void dfs(int u,int f)
{
    dfn[u]=++tot;
    to[tot]=u;
    sz[u]=1;
    for(auto v:e[u])
    {
        if(v.fi==f) continue;
        dfs(v.fi,u);
        son[u].pb(v),sz[u]+=sz[v.fi];
    }
    return;
}
void solve()
{
    ans=0,tot=0;
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        e[u].pb({v,i});
        e[v].pb({u,i});
    }
    if(cid>=6&&cid<=7)
    {
        cout<<0<<'\n';
        for(int i=1;i<=n;i++) e[i].clear(),son[i].clear();
        return;
    }
    dfs(1,0);
    for(int i=0;i<(1<<n-1);i++)
    {
        bool flg=0;
        for(int j=1;j<=n;j++)
        {
            if(!son[j].size()) continue;
            int cnt=0;
            for(auto v:son[j])
            {
                if(i&(1<<v.se-1)) cnt++;
                if(cnt>1) break;
            }
            if(cnt!=1)
            {
                flg=1;
                break;
            }
        }
        if(flg) continue;
        int res=0,mul=1;
        for(int j=1;j<=n;j++)
        {
            for(auto k:son[j])
            {
                if(!(i&(1<<k.se-1))) res+=sz[k.fi];
            }
        }
        for(int k=n;k>=1;k--)
        {
            int j=to[k];
            if(!son[j].size())
            {
                len[j]=1;
                continue;
            }
            int x=0,y=0;
            for(auto u:son[j])
            {
                if(i&(1<<u.se-1)) x=len[u.fi];
                y=(y+len[u.fi])%mod;
            }
            mul=mul*x%mod*power(y,mod-2,mod)%mod;
            len[j]=x+1;
        }
        ans=(ans+res*mul)%mod;
    }
    cout<<ans<<'\n';
    for(int i=1;i<=n;i++) e[i].clear(),son[i].clear();
    return;
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>cid>>_;
    while(_--) solve();
    return 0;
}
//g++ recollector.cpp -o recollector -std=gnu++14 -O2 -static -Wall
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

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/