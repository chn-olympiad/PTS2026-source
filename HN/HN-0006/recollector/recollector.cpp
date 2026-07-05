#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int M=5005,mod=998244353;
int f[M][M],g[M],h[M],T,n,_,ans,w[M],tmp,inv[M];
int dep[M];
int siz[M];
vector<int>e[M];
inline int pw(int x,int y){
    int ans=1;
    for(;y;y>>=1,x=x*x%mod)if(y&1)ans=ans*x%mod;
    return ans;
}
// void dfs(int x,int fx){
//     int sum=0,tmp;
//     siz[x]=1;
//     for(int y:e[x]){
//         if(y^fx){
//             dfs(y,x);
//             siz[x]+=siz[y];
//             sum+=dep[y];
//         }
//     }
//     tmp=pw(sum,mod-2);
//     for(int y:e[x]){
//         if(y^fx){
//             ans=(ans+(sum-dep[y]+mod)%mod*tmp%mod*siz[y])%mod;
//             dep[x]=(dep[x]+dep[y]*dep[y]%mod*tmp%mod)%mod;
//         }
//     }
//     dep[x]++;
// }
void dfs(int x,int fx){
    siz[x]=1;dep[x]=1;
    // memset(g,0,sizeof(g));
    // memset(h,0,sizeof(h));
    for(int y:e[x]){
        if(y^fx){
            dfs(y,x);
            dep[x]=max(dep[x],dep[y]+1);
            // memset(h,0,sizeof(h));
            // for(int i=siz[x];i>=0;i--){
            //     for(int j=1;j<=dep[y];j++){
            //         h[i+j]=(h[i+j]+f[y][j]*g[i])%mod;
            //     }
            // }
            siz[x]+=siz[y];
            // for(int i=0;i<=siz[x];i++)g[i]=h[i],h[i]=0;
        }
    }
    for(int y:e[x]){
        if(y==fx)continue;
        
        // for(int i=0;i<=siz[x];i++)h[i]=g[i];
        // for(int i=0;i<=siz[x]-siz[y];i++){
        //     for(int j=1;j<=dep[y];j++){

        //     }
        // }
        // for(int i=1;i<=dep[y];i++){
        //     for(int j=0;j<=siz[x]-siz[y];j++){
        //         int val=f[y][i]*g[j]%mod*i%mod*inv[i+j];
        //         w[y]=(w[y]+val)%mod;
        //         f[x][i+1]=(f[x][i+1]+val)%mod;
        //     }
        // }

        memset(g,0,sizeof(g));
        memset(h,0,sizeof(h));
        g[0]=1;tmp=0;
        for(int z:e[x]){
            if(z==fx||z==y)continue;
            for(int j=tmp;j>=0;j--){
                for(int i=1;i<=dep[z];i++){
                    h[i+j]=(h[i+j]+f[z][i]*g[j])%mod;
                }
            }
            tmp+=dep[z];
            for(int i=0;i<=tmp;i++)g[i]=h[i],h[i]=0;
        }
        for(int i=1;i<=dep[y];i++){
            for(int j=0;j<=tmp;j++){
                int val=f[y][i]*g[j]%mod*i%mod*inv[i+j];
                w[y]=(w[y]+val)%mod;
                f[x][i+1]=(f[x][i+1]+val)%mod;
            }
        }
        ans=(ans+(1-w[y]+mod)%mod*siz[y])%mod;
    }
    if(e[x].size()==1)f[x][1]=1;
}
void sol(){
    cin>>n;ans=0;
    memset(f,0,sizeof(f));
    // memset(g,0,sizeof(g));
    for(int i=1;i<=n;i++)dep[i]=w[i]=0,e[i].clear();
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    dfs(1,0);
    cout<<ans<<"\n";
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>_>>T;
    for(int i=1;i<=5000;i++)inv[i]=pw(i,mod-2);
    while(T--)sol();
    return 0;
}