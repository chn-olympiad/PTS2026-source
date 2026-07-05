#include<bits/stdc++.h>
using namespace std;
const int N=5050,mod=998244353;
int subid,n;
vector<int> E[N];
int f[N][N],dp[N][N],tmp[N],siz[N],h[N];
int inv[N];
int qp(int a,int b){
    int x=1;
    for(;b;b>>=1,a=1ll*a*a%mod)if(b&1) x=1ll*x*a%mod;
    return x;
}
void pdfs(int u,int pa){
    siz[u]=1;h[u]=0;
    for(auto v:E[u]){
        if(v==pa) continue;
        pdfs(v,u);siz[u]+=siz[v];
        if(siz[v]>siz[h[u]]) h[u]=v;
    }
}
int ans=0;
void dfs(int u,int pa){
    int cur=0;
    memset(dp[u],0,sizeof(dp[u]));dp[u][0]=1;
    memset(f[u],0,sizeof(f[u]));
    for(auto v:E[u]){
        if(v==pa||v==h[u]) continue;
        dfs(v,u);
        memset(tmp,0,sizeof(tmp));
        for(int i=0;i<=cur;i++){
            for(int j=1;j<=siz[v];j++){
                tmp[i+j]=(tmp[i+j]+1ll*dp[u][i]*f[v][j])%mod;
            }
        }memcpy(dp[u],tmp,sizeof(dp[u]));
        cur+=siz[v];
    }
    if(h[u]){
        dfs(h[u],u);
        memset(tmp,0,sizeof(tmp));
        for(int i=1;i<=siz[h[u]];i++){
            for(int j=0;j<=cur;j++){
                f[u][i+1]=(f[u][i+1]+1ll*f[h[u]][i]*dp[u][j]%mod*inv[i+j]%mod*i)%mod;
                ans=(ans+1ll*f[h[u]][i]*dp[u][j]%mod*inv[i+j]%mod*j%mod*siz[h[u]])%mod;
                tmp[i+j]=(tmp[i+j]+1ll*dp[u][j]*f[h[u]][i])%mod;   
            }
        }memcpy(dp[u],tmp,sizeof(dp[u]));
        for(auto v:E[u]){
            if(v==pa||v==h[u]) continue;
            memcpy(tmp,dp[u],sizeof(tmp));
            int pos=0;while(f[v][pos]==0) pos++;
            int iv=qp(f[v][pos],mod-2);
            for(int i=0;i<=siz[u]-siz[v];i++){
                tmp[i]=1ll*tmp[i+pos]*iv%mod;
                for(int j=1;j<=siz[v];j++){
                    tmp[i+j]=(tmp[i+j]+mod-1ll*tmp[i]*f[v][j]%mod)%mod;
                }
            }
            for(int i=0;i<=siz[u]-siz[v];i++){
                for(int j=1;j<=siz[v];j++){
                    //cout<<u<<' '<<i<<' '<<j<<' '<<f[v][j]<<' '<<tmp[i]<<endl;
                    int val=1ll*f[v][j]*tmp[i]%mod;
                    f[u][j+1]=(f[u][j+1]+1ll*val%mod*inv[i+j]%mod*j)%mod;
                    ans=(ans+1ll*val%mod*inv[i+j]%mod*(i*siz[v]))%mod;
                }
            }
        }
    }else{
        f[u][1]=1;
    }
    /*for(int i=0;i<=n;i++){
        cout<<u<<' '<<i<<' '<<f[u][i]*10ll%mod<<' '<<dp[u][i]<<endl;
    }cout<<u<<' '<<ans<<endl;*/
}
void slv(){
    cin>>n;
    for(int i=1;i<=n;i++) E[i].clear();
    for(int i=1;i<=n;i++) inv[i]=qp(i,mod-2);
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        E[u].push_back(v);
        E[v].push_back(u);
    }ans=0;pdfs(1,0);dfs(1,0);
    cout<<ans<<'\n';
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int t;cin>>subid>>t;
    while(t--) slv();
    return 0;
}