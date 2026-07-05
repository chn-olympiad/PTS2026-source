#include "starmap.h"
#include <random>

void init(int c,int t){return ;}

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    std::vector<std::vector<bool> > g(n+1,std::vector<bool>(n+1,0));
    std::vector<int> f(n+1,n);
    std::vector<std::vector<int> > operation;

    for(auto i=0;i<m;++i){
        g[u[i]][v[i]]=g[v[i]][u[i]]=1;
        --f[u[i]];--f[v[i]];
    }
    for(auto i=0;i<=n;++i){g[0][i]=1;}

    int ans=m,pos=0,sum=ans;

    std::mt19937 md(time(0));

    for(auto _=1;_<=p;++_){
        std::vector<int> c;
        std::vector<bool> vis(n+1,0);
        int s=0,x=md()%n+1;
        c.push_back(x);vis[x]=1;
        for(auto j=2;j<=k;++j){
            int d=0,x=n,y=0;
            for(auto i=1;i<=n;++i){
                if(vis[i]){continue;}
                int sum=0,num=0;
                for(auto v : c){sum+=g[i][v];}
                if(sum<x){d=i;x=sum;y=f[i];}
                if(sum==x && y<f[i]){d=i;y=f[i];}
            }
            if(!d){break;}
            c.push_back(d);
            vis[d]=1;
            s+=x;
        }
        if(c.size()!=k){break;}
        int num=0;
        for(auto i : c){
            for(auto j : c){
                if(i==j){continue;}
                if(g[i][j]){++f[i];--num;}
                else{--f[i];++num;}
                g[i][j]=g[i][j]^1;
            }
        }
        sum+=(num>>1);
        if(sum>ans){ans=sum;pos=_;}
        operation.push_back(std::move(c));
    }
    operation.resize(pos);

    report(ans);

    for(auto &i : operation){invert(i);}
}
/*
gugugaga!
*/
