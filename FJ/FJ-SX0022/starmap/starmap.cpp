#include "starmap.h"
#include<bits/stdc++.h>

namespace xcy{
typedef int ll;
typedef std::pair<ll,ll> sp;
const int MAXN=505;
#define fi first
#define se second
#define emp emplace
#define emb emplace_back
#define ppb pop_back
#define vc std::vector

ll ed[505][505],nw[505],rd[505],n,m,p,i,j,k,l,ans;
vc<ll>res;
inline void dfs(ll N)
{
    for(;nw[N]<=n;)
    {
        while(!ed[N][nw[N]]&&nw[N]<=n)++nw[N];
        if(nw[N]<=n)ed[N][nw[N]]=ed[nw[N]][N]=0,dfs(nw[N]);
    }
    res.emb(N);
}
void solve3(ll lim,vc<ll>u,vc<ll>v)
{
    memset(ed,0,sizeof(ed));memset(rd,0,sizeof(rd));ans=n*(n-1)/2;
    for(i=1;i<=n;++i)for(j=i+1;j<=n;++j)ed[i][j]=ed[j][i]=1,rd[i]^=1,rd[j]^=1;
    for(i=0;i<m;++i)ed[u[i]][v[i]]=ed[v[i]][u[i]]=0,rd[u[i]]^=1,rd[v[i]]^=1;
    for(i=1,j=0;i<=n;++i)if(rd[i]&&j)--ans,ed[i][j]^=1,ed[j][i]^=1,j=0;else if(rd[i])j=i;
    report(ans);for(i=1;i<=n;++i)nw[i]=1;
    res.clear();dfs(1);std::reverse(res.begin(),res.end());
    if(res.size()<=2)return;invert(vc<ll>{res[0],res[1],res[2]});
    for(i=3;i<res.size();++i)
    {
        if(res[i]==res[0]){i+=2;if(i>=res.size())break;}
        invert(vc<ll>{res[0],res[i-1],res[i]});
    }
}
void solve(ll _n,ll _m,ll _p,ll lim,vc<ll>u,vc<ll>v)
{
    n=_n,m=_m,p=_p;if(p==3){solve3(lim,u,v);return;}
    //std::cerr<<n<<' '<<m<<' '<<p<<'\n';
    if(p%4==0)report(n*(n-1)/2-((n*(n-1)/2-m)&1));
    if(p%4==2)report(n*(n-1)/2);
    if(p&1)
    {
        memset(ed,0,sizeof(ed));memset(rd,0,sizeof(rd));ans=n*(n-1)/2;
        for(i=1;i<=n;++i)for(j=i+1;j<=n;++j)ed[i][j]=ed[j][i]=1,++rd[i],++rd[j];
        for(i=0;i<m;++i)ed[u[i]][v[i]]=ed[v[i]][u[i]]=0,--rd[u[i]],--rd[v[i]];
        for(i=1,j=0;i<=n;++i)if((rd[i]&1)&&j)--ans,j=0;else if(rd[i]&1)j=i;
        if(p%4==1){if(ans==n*(n-1)/2)
                {j=0;for(i=1;i<=n;++i)if(rd[i]<n-1)++j;if(!(j&1))ans-=3;}
            else{j=0;for(i=1;i<=n;++i)if(rd[i]<=n-3)++j;if(!(j&1))--ans;}}
        report(ans);
    }
}

#undef fi
#undef se
#undef emp
#undef emb
#undef ppb
#undef vc
}

void init(int c, int t) {return;}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {return xcy::solve(n,m,k,p,u,v);}
