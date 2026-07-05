#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int du[505],g[505][505],in[505];
vector<int> ga[505];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=1;i<=n;i++)du[i]=0;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)g[i][j]=0;
    for(int i=0;i<m;i++){
        du[u[i]]++,du[v[i]]++;
        g[u[i]][v[i]]=1;
    }
    int cnt=0,tot=n*(n-1)/2;
    if(k&1)for(int i=1;i<=n;i++)if((n-1-du[i])&1)cnt++;
    // cout<<cnt<<'\n';
    int lim=n*(n-1)/2-cnt/2;
    int lim2=n*(n-1)/2;
    if(k%4<=1)lim2=(lim-m)/2*2+m;
    if(!cnt&&k%4==1)report(lim2-2);
    else report(min(lim,lim2));
    if(k==2){
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(!g[i][j])invert({i,j});
        return;
    }
    if(k==3){
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)g[i][j]^=1;
        for(int i=1;i<=n;i++)du[i]=n-1-du[i],ga[i].clear(),in[i]=0;
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(g[i][j])g[j][i]=1,ga[i].push_back(j),ga[j].push_back(i);
        queue<int> Q;
        for(int i=1;i<=n;i++)if(du[i]>=2)Q.push(i),in[i]=1;
        while(!Q.empty()){
            int x=Q.front();
            Q.pop(),in[x]=0;
            if(du[x]<2)continue;
            while(!g[x][ga[x].back()]){
                ga[x].pop_back();
                // assert(ga[x].size());
            }
            int t1=ga[x].back(); ga[x].pop_back();
            while(!g[x][ga[x].back()]||ga[x].back()==t1){
                ga[x].pop_back();
                // assert(ga[x].size());
            }
            int t2=ga[x].back(); ga[x].pop_back();
            du[x]-=2;
            g[x][t1]=g[x][t2]=g[t1][x]=g[t2][x]=0;
            if(du[x]>=2)Q.push(x),in[x]=1;
            // cout<<"# "<<x<<' '<<t1<<' '<<t2<<endl;
            invert({x,t1,t2});
            du[t1]--,du[t2]--;
            if(g[t1][t2])g[t1][t2]=g[t2][t1]=0,du[t1]--,du[t2]--;
            else g[t1][t2]=g[t2][t1]=1,du[t1]++,du[t2]++,ga[t1].push_back(t2),ga[t2].push_back(t1);
            if(du[t1]>=2&&!in[t1])Q.push(t1),in[t1]=1;
            if(du[t2]>=2&&!in[t2])Q.push(t2),in[t2]=1;
        }
        return ;
    }
    return ;
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)g[i][j]^=1,g[j][i]=g[i][j];
    while(1){
        int fd=0;
        for(int i=1;i<=n&&!fd;i++)for(int j=1;!fd&&j<=n;j++)if(j!=i&&g[i][j]){
            for(int y=1;y<=n;y++)if(y!=i&&y!=j&&g[j][y]){
                for(int t=1;t<=n;t++)if(t!=y&&t!=i&&t!=j&&g[y][t]){
                    // cout<<"## "<<i<<' '<<j<<' '<<g[i][j]<<endl;
                    fd=1;
                    vector<int> vv;
                    int now=0;
                    for(int x=1;x<=n;x++)if(x!=i&&x!=j&&x!=y&&x!=t){
                        vv.push_back(x);
                        now++;
                        if(now==k-2)break;
                    }
                    vv.push_back(i),vv.push_back(j);
                    invert(vv),vv.pop_back(),vv.pop_back();
                    vv.push_back(j),vv.push_back(y);
                    invert(vv),vv.pop_back(),vv.pop_back();
                    vv.push_back(y),vv.push_back(t);
                    invert(vv),vv.pop_back(),vv.pop_back();
                    vv.push_back(i),vv.push_back(t);
                    invert(vv),vv.pop_back(),vv.pop_back();
                    g[i][j]=g[j][i]=0,g[i][t]^=1,g[t][i]^=1,g[j][y]=g[y][j]=g[y][t]=g[t][y]=0;
                    // cout<<i<<' '<<j<<' '<<g[i][j]<<endl;
                    break;
                }
                if(fd)break;
            }
            if(fd)break;
        }
        if(!fd)break;
    }
    // for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(g[i][j])cout<<i<<' '<<j<<'\n';
}
