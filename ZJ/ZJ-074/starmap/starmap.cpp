#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

namespace yl
{
#define rg register
mt19937 gen(random_device{}());
    
    const int N=500;
    const int P=2e5;
    int n,m,k,p;
    bool e[N+5][N+5];
    
    vector<int>ans[P+5];int res,cnt;

    inline void solve2()
    {
        cnt=0;
        for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j)
            if(!e[i][j]) e[i][j]^=1,ans[++cnt]={i,j};
        res=0;for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j) res+=e[i][j];
        report(res);for(rg int i=1;i<=cnt&&i<=p;++i) invert(ans[i]);
    }
    inline void solve3()
    {
        cnt=0;
        for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j) for(rg int l=j+1;l<=n;++l)
            if(e[i][j]+e[i][l]+e[j][l]<2) e[i][j]^=1,e[i][l]^=1,e[j][l]^=1,ans[++cnt]={i,j,l};
        for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j) for(rg int l=j+1;l<=n;++l)
            if(e[i][j]+e[i][l]+e[j][l]<2) e[i][j]^=1,e[i][l]^=1,e[j][l]^=1,ans[++cnt]={i,j,l};
        for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j) for(rg int l=j+1;l<=n;++l)
            if(e[i][j]+e[i][l]+e[j][l]<2) e[i][j]^=1,e[i][l]^=1,e[j][l]^=1,ans[++cnt]={i,j,l};
        for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j) for(rg int l=j+1;l<=n;++l)
            if(e[i][j]+e[i][l]+e[j][l]<2) e[i][j]^=1,e[i][l]^=1,e[j][l]^=1,ans[++cnt]={i,j,l};
        for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j) for(rg int l=j+1;l<=n;++l)
            if(e[i][j]+e[i][l]+e[j][l]<2) e[i][j]^=1,e[i][l]^=1,e[j][l]^=1,ans[++cnt]={i,j,l};
        for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j) for(rg int l=j+1;l<=n;++l)
            if(e[i][j]+e[i][l]+e[j][l]<2) e[i][j]^=1,e[i][l]^=1,e[j][l]^=1,ans[++cnt]={i,j,l};
        res=0;for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j) res+=e[i][j];
        report(res);for(rg int i=1;i<=cnt&&i<=p;++i) invert(ans[i]);
    }

    int a[N+5];
    void dfs(const int pos,const int x)
    {
        if(x>k)
        {
            int tmp=0;
            for(rg int i=1;i<=k;++i)
                for(rg int j=i+1;j<=k;++j)
                    tmp+=e[a[i]][a[j]];
            if(tmp*2<(k-1)*k/2)
            {
                ans[++cnt].clear();
                for(rg int i=1;i<=k;++i)
                    ans[cnt].push_back(a[i]);
                for(rg int i=1;i<=k;++i)
                    for(rg int j=i+1;j<=k;++j)
                        e[a[i]][a[j]]^=1;
            }return ;
        }if(pos>n) return ;
        dfs(pos+1,x),a[x]=pos,dfs(pos+1,x+1);
    }

    inline void solve()
    {
        if(k==2) solve2();
        else if(k==3) solve3();
        else
        {
            cnt=0,dfs(1,1),dfs(1,1),dfs(1,1),dfs(1,1),dfs(1,1);
            res=0;for(rg int i=1;i<=n;++i) for(rg int j=i+1;j<=n;++j) res+=e[i][j];
            report(res);for(rg int i=1;i<=cnt&&i<=p;++i) invert(ans[i]);
        }
    }
#undef rg
}


#define rg register
void init(int c,int t){return ;}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
    yl::n=n,yl::m=m,yl::k=k,yl::p=p;
    memset(yl::e,0,sizeof(yl::e));
    for(rg int i=0;i<m;++i) yl::e[u[i]][v[i]]=yl::e[v[i]][u[i]]=true;
    return yl::solve();
}
#undef rg
