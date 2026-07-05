#include <bits/stdc++.h>
#define int long long
using namespace std;
constexpr int maxn=5e3+14;
constexpr int mod=998244353;

int c,t;
int n;
vector<pair<int,int>>gra[maxn];
inline int qpow(int a,int b,int p)
{
    int res=1;
    while(b)
    {
        if(b&1)
        {
            res=res*a%p;
        }
        a=a*a%p;
        b>>=1;
    }
    return res;
}
int a[maxn];
int lian[maxn];
bool vis[maxn];
int fa[maxn];
int tot[maxn];
int shu[maxn];
bool change[maxn];
void dfs0(int u,int p)
{
    fa[u]=p;
    for(pair<int,int>i:gra[u])
    {
        if(i.first==p)
        {
            continue;
        }
        dfs0(i.first,u);
    }
}
void dfs1(int u,int p)
{
    lian[u]=0;
    a[u]=0;
    shu[u]=0;
    for(pair<int,int>i:gra[u])
    {
        int v=i.first;
        if(v==p)
        {
            continue;
        }
        dfs1(v,u);
        if(vis[i.second]==1)
        {
            lian[u]=lian[v];
        }
    }
    ++lian[u];
}
void dfs001(int u,int p)
{
    int sum=0;
    for(pair<int,int>i:gra[u])
    {
        int v=i.first;
        if(v==p)
        {
            continue;
        }
        sum+=lian[v];
    }
    for(pair<int,int>i:gra[u])
    {
        int v=i.first;
        if(v==p)
        {
            continue;
        }
        //printf("1");
        a[v]=lian[v]*qpow(sum,mod-2,mod)%mod;
        if(u!=1)
        {
            a[v]=a[v]*a[u]%mod;
        }
        shu[v]=shu[u]+(!vis[i.second]);
        dfs001(v,u);
    }
    if(change[u])
    {
        change[u]=0;
        tot[u]+=a[u]*shu[u]%mod;
    }
    //tot[u]+=a[u]*shu[u]%mod;
}
void dfs_path(int cur)
{
    if(cur==n+1)
    {
        //printf("qwq\n");
        dfs1(1,0);
        dfs001(1,0);
        return ;
    }
    //printf("%lld\n",cur);
    for(pair<int,int>i:gra[cur])
    {
        if(i.first!=fa[cur])
        {
            vis[i.second]=1;
            change[cur]=1;
            dfs_path(cur+1);
            vis[i.second]=0;
        }
    }
    if(gra[cur].size()==1&&fa[cur]!=0)
    {
        change[cur]=1;
        dfs_path(cur+1);
    }
}
void sub1()
{
    dfs0(1,0);
    dfs_path(1);
    int ans=0;
    for(int i=1;i<=n;++i)
    {
        //printf("%lld\n",a[i]);
        ans=(ans+tot[i])%mod;
    }
    printf("%lld\n",ans);
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    while(t--)
    {
        for(int i=1;i<=n;++i)
        {
            gra[i].clear();
            tot[i]=0;
        }
        scanf("%lld",&n);
        bool o=1;
        for(int i=1;i<n;++i)
        {
            int u,v;
            scanf("%lld%lld",&u,&v);
            if(u!=i||v!=i+1)
            {
                o=0;
            }
            gra[u].push_back({v,i});
            gra[v].push_back({u,i});
        }
        
            printf("0\n");
            
        
        
        

    }

    return 0;
}

