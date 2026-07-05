#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,mod=998244353;
int c,t,n,u,v,ans,siz[N],f[N][N],dp[N],F[N],las[N],inv[N];
vector<int> g[N];
int qpow(int a,int b){
    int t=1;
    while(b){
        if(b&1)t=t*a%mod;
        b/=2,a=a*a%mod;
    }
    return t;
}
void dfs(int x,int fx){
    siz[x]=1;
    for(int y:g[x]){
        if(y==fx)continue;
        dfs(y,x),ans+=siz[y];
        siz[x]+=siz[y];
    }
    if(siz[x]==1){f[x][1]=1;return;}
    for(int y:g[x]){
        if(y==fx)continue;
        memset(dp,0,sizeof(dp));
        dp[0]=1;
        for(int z:g[x]){
            if(z==fx||y==z)continue;
            for(int j=0;j<=siz[x]-siz[y]-1;j++)F[j]=dp[j],dp[j]=0;
            // for(int k=0;k<=siz[x]-siz[y]-1;k++)for(int j=1;j<=siz[z];j++)if(k+j<=n)dp[k+j]=(dp[k+j]+F[k]*f[z][j])%mod;
            for(int k=0;k<=siz[x];k++)for(int j=1;j<=min(siz[z],k);j++)dp[k]=(dp[k]+F[k-j]*f[z][j])%mod;
            // for(int k=2;k<=siz[x];k++){
            //     for(int j=2;j<=min(siz[z],k);j++)dp[k]=(dp[k]-F[k-j]*f[z][j]%mod+mod)%mod;
            //     if(dp[k]!=F[k-1]*f[z][1]%mod)cout<<"No\n";
            // }
            // for(int j=0;j<=siz[x]-siz[y]-1;j++)dp[j]=0;
            // for(int k=0;k<=siz[x];k++)for(int j=1;j<=min(siz[z],k);j++)dp[k]=(dp[k]+F[k-j]*f[z][j])%mod;
        }
        int tmp=0;
        for(int j=1;j<=siz[y];j++){
            for(int k=0;k<=siz[x]-siz[y]-1;k++){
                int num=dp[k]*f[y][j]%mod*j%mod*inv[k+j]%mod;
                tmp=(tmp+num)%mod;
                f[x][j+1]=(f[x][j+1]+num)%mod;
            }
        }
        ans=(ans-tmp*siz[y]%mod+mod)%mod;
    }
    return;
}
// void dfs(int x,int fx){
//     memset(dp,0,sizeof(dp));
//     dp[0]=siz[x]=1;
//     int son=0;
//     for(int y:g[x]){
//         if(y==fx)continue;
//         dfs(y,x),ans+=siz[y],son++;
//     }
//     for(int y:g[x]){
//         if(y==fx)continue;
//         for(int j=0;j<=siz[x];j++)F[j]=dp[j],dp[j]=0;
//         for(int k=0;k<=siz[x];k++)for(int j=1;j<=siz[y];j++)dp[k+j]=(dp[k+j]+F[k]*f[y][j])%mod;
//         // for(int k=2;k<=siz[x];k++){
//         //     for(int j=2;j<=min(siz[y],k);j++)dp[k]=(dp[k]-F[k-j]*f[y][j]%mod+mod)%mod;
//         //     if(dp[k]!=F[k-1]*f[y][1]){
//         //         cout<<"No\n";
//         //     }
//         // }
//         // for(int j=0;j<=siz[x];j++)dp[j]=0;
//         // for(int k=0;k<=siz[x];k++)for(int j=1;j<=siz[y];j++)dp[k+j]=(dp[k+j]+F[k]*f[y][j])%mod;
//         siz[x]+=siz[y];
//     }
//     if(son==0){f[x][1]=1;return;}
//     if(son<=1){
//         for(int y:g[x]){
//         if(y==fx)continue;
//         memset(dp,0,sizeof(dp));
//         dp[0]=1;
//         for(int z:g[x]){
//             if(z==fx||y==z)continue;
//             for(int j=0;j<=siz[x]-siz[y]-1;j++)F[j]=dp[j],dp[j]=0;
//             // for(int k=0;k<=siz[x]-siz[y]-1;k++)for(int j=1;j<=siz[z];j++)if(k+j<=n)dp[k+j]=(dp[k+j]+F[k]*f[z][j])%mod;
//             for(int k=0;k<=siz[x];k++)for(int j=1;j<=min(siz[z],k);j++)dp[k]=(dp[k]+F[k-j]*f[z][j])%mod;
//             // for(int k=2;k<=siz[x];k++){
//             //     for(int j=2;j<=min(siz[z],k);j++)dp[k]=(dp[k]-F[k-j]*f[z][j]%mod+mod)%mod;
//             //     if(dp[k]==F[k-1]*f[z][1]%mod){
//             //         cout<<"yes\n";

//             //     }
//             //     else cout<<"No\n";
//             // }
//             // for(int j=0;j<=siz[x]-siz[y]-1;j++)dp[j]=0;
//             // for(int k=0;k<=siz[x];k++)for(int j=1;j<=min(siz[z],k);j++)dp[k]=(dp[k]+F[k-j]*f[z][j])%mod;
//         }
//         int tmp=0;
//         for(int j=1;j<=siz[y];j++){
//             for(int k=0;k<=siz[x]-siz[y]-1;k++){
//                 int num=dp[k]*f[y][j]%mod*j%mod*inv[k+j]%mod;
//                 tmp=(tmp+num)%mod;
//                 f[x][j+1]=(f[x][j+1]+num)%mod;
//             }
//         }
//         ans=(ans-tmp*siz[y]%mod+mod)%mod;
//     }
//         return;
//     }
//     for(int y:g[x]){
//         if(y==fx)continue;
//         for(int j=0;j<=siz[x];j++)F[j]=las[j]=dp[j],dp[j]=0;
//         // dp[0]=1;
//         for(int k=2;k<=siz[x];k++){
//             for(int j=2;j<=min(siz[y],k-1);j++)F[k]=(F[k]-dp[k-j]*f[y][j]%mod+mod)%mod;
//             dp[k-1]=F[k]*qpow(f[y][1],mod-2)%mod;
//         }
//         for(int j=0;j<=siz[x];j++)F[j]=dp[j],dp[j]=0;
//         for(int k=0;k<=siz[x];k++)for(int j=1;j<=min(siz[y],k);j++)dp[k]=(dp[k]+F[k-j]*f[y][j])%mod;
//         for(int k=0;k<=siz[x];k++)if(dp[k]!=las[k]){
//             cout<<k<<" "<<siz[x]<<" "<<dp[k]<<" "<<las[k]<<"\n";
//             cout<<"no\n";
//         }
//         int tmp=0;
//         for(int j=1;j<=siz[y];j++){
//             for(int k=0;k<=siz[x]-siz[y]-1;k++){
//                 int num=dp[k]*f[y][j]%mod*j%mod*inv[k+j]%mod;
//                 tmp=(tmp+num)%mod;
//                 f[x][j+1]=(f[x][j+1]+num)%mod;
//             }
//         }
//         for(int j=0;j<=siz[x];j++)dp[j]=las[j];
//         ans=(ans-tmp*siz[y]%mod+mod)%mod;
//     }
//     return;
// }
void solve(){
    cin>>n,ans=0;
    memset(f,0,sizeof(f));
    for(int i=1;i<=n;i++)g[i].clear(),inv[i]=qpow(i,mod-2);
    for(int i=1;i<n;i++){
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    cout<<ans<<"\n";
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--)solve();
    return 0;
}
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
*/