#include"starmap.h"
#include<bits/stdc++.h>
#define popcnt __builtin_popcount
using namespace std;
int C;
void init(int c, int t) {
    C=c;
    return;
}
namespace AAA{
    int deg[509];
    int g[509][509];
    void solve(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v){
        for(int i=1;i<=n;i++){
            deg[i]=n-1;
            for(int j=1;j<=n;j++)g[i][j]=(i!=j);
        }
        for(int i=0;i<m;i++)deg[u[i]]--,deg[v[i]]--,g[u[i]][v[i]]=g[v[i]][u[i]]=0;
        int ans=0;
        for(int i=1;i<=n;i++){
            if(deg[i]&1)ans++;
        }
        ans>>=1;
        report(n*(n-1)/2-ans);
        for(int u=1;u<=n;u++){
            if(deg[u]<=1)continue;
            while(deg[u]>=2){
                int x=0,y=0;
                for(int i=1;i<=n;i++){
                    if(g[u][i]){
                        if(!x)x=i;
                        else{
                            y=i;break;
                        }
                    }
                }
                invert({u,x,y});
                deg[u]-=2;deg[x]--;deg[y]--;
                g[u][x]=g[x][u]=g[u][y]=g[y][u]=0;
                if(g[x][y]){
                    g[x][y]=g[y][x]=0;
                    deg[x]--;deg[y]--;
                }
                else{
                    g[x][y]=g[y][x]=1;
                    deg[x]++;deg[y]++;
                }
            }
        }
    }
}
namespace BBB{
    int g[509][509];
    void solve(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++)g[i][j]=(i!=j);
        }
        for(int i=0;i<m;i++)g[u[i]][v[i]]=g[v[i]][u[i]]=0;
        report(n*(n-1)/2);
        for(int u=1;u<=n;u++){
            for(int v=1;v<=n;v++){
                if(g[u][v]){
                    invert({u,v});
                    g[u][v]=g[v][u]=0;
                }
            }
        }
    }
}
namespace CCC{
    int g[10][10];
    int a[30];
    int cnt=0;
    bitset<128> b[30];
    void insert(int x,int z){
        bitset<128> y;y.reset();y[z]=1;
        for(int i=27;~i;--i){
            if(x>>i&1){
                if(!a[i]){a[i]=x;b[i]=y;++cnt;return;}
                else {x^=a[i],y^=b[i];}
            }
        }assert(!x);
    }
    int c[128];
    void solve(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v){
        for(int i=0;i<=28;i++)a[i]=0,b[i].reset();
        int tot=0;
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                g[i][j]=g[j][i]=tot;++tot;
            }
        }
        tot=0;cnt=0;
        for(int i=0;i<(1<<n);i++){
            if(popcnt(i)==k){
                int t=0;c[++tot]=i;
                for(int u=0;u<n;u++){
                    if(!(i>>u&1))continue;
                    for(int v=u+1;v<n;v++){
                        if(!(i>>v&1))continue;
                        t|=1<<g[u][v];
                    }
                }
                insert(t,tot);
            }
        }
        int Z=0,Y=0;
        for(int i=0;i<m;i++){
            Z|=(1<<g[u[i]-1][v[i]-1]);
        }
        if(cnt<=26){
            cnt=0;
            for(int i=0;i<=27;i++){
                if(a[i])cnt|=(1<<i);
            }
            int X=cnt;
            int mx=popcnt(Z);
            for(;X;X=(X-1)&cnt){
                int t=Z;
                for(int j=0;j<=27;j++){
                    if(X>>j&1)t^=a[j];
                }
                if(popcnt(t)>mx){
                    Y=X;mx=popcnt(t);
                }
            }report(mx);
        }
        else{
            if(cnt==28)report(28),Z^=(1<<28)-1;
            if(cnt==27)report(28-(m&1)),Z^=(1<<(28-(m&1)))-1;
            Y=0;
            for(int i=27;~i;--i){
                if(Z>>i&1){
                    Y|=(1<<i);
                    Z^=a[i];
                }
            }assert(!Z);
        }
        bitset<128> ans;ans.reset();
        for(int i=0;i<=27;i++){
            if(Y>>i&1)ans^=b[i];
        }
        for(int i=1;i<=tot;i++){
            if(ans[i]){
                vector<int> qwq;qwq.clear();
                for(int j=0;j<n;j++){
                    if(c[i]>>j&1)qwq.push_back(j+1);
                }
                invert(qwq);
            }
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v){
    if(k==3){
        AAA::solve(n,m,k,p,u,v);return;
    }
    else if(k==2){
        BBB::solve(n,m,k,p,u,v);return;
    }
    else if(n<=8){
        CCC::solve(n,m,k,p,u,v);return;
    }
}
