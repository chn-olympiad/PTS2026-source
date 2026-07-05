#include<bits/stdc++.h>
using namespace std;
#define spc putchar(' ')
#define enl putchar('\n')
#define int long long
int read(){
    int res=0,f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        res=(res<<3)+(res<<1)+(c^48);
        c=getchar();
    }
    return res*f;
}
const int mod=998244353;
int ksm(int a,int k){
    int res=1;
    while(k){
        if(k&1)res=res*a%mod;
        a=a*a%mod;
        k>>=1;
    }
    return res;
}
const int N=5005;
int n;
vector<int>g[N];
int ff[N][N];
int dp[N][N],f[N][N],tmp[N][N],tt[N],siz[N],inv[N];
void dfs(int u,int fa){
    siz[u]=0;
    tmp[u][0]=1;
    for(auto v:g[u]){
        if(v==fa)continue;
        dfs(v,u);
    }
    for(auto v:g[u]){
        if(v==fa)continue;
        for(int i=0;i<=n;i++)tmp[u][i]=0;
        tmp[u][0]=1;siz[u]=0;
        for(auto x:g[u]){
            if(x==v||x==fa)continue;
            for(int i=0;i<=siz[u]+siz[x];i++)tt[i]=0;
            for(int i=0;i<=siz[u];i++)
                for(int j=0;j<=siz[x];j++)
                    (tt[i+j]+=(tmp[u][i]*f[x][j])%mod)%=mod;
            for(int i=0;i<=siz[u]+siz[x];i++)tmp[u][i]=tt[i];
            siz[u]+=siz[x];
        }
        for(int j=0;j<=siz[u];j++)
        for(int i=1;i<=siz[v];i++){
            (ff[v][i]+=f[v][i]*i%mod*inv[i+j]%mod*tmp[u][j]%mod)%=mod;
            (f[u][i+1]+=f[v][i]*i%mod*inv[i+j]%mod*tmp[u][j]%mod)%=mod;
        }
    }
    siz[u]=1;
    for(auto v:g[u]){
        if(v==fa)continue;
        siz[u]+=siz[v];
    }
    if(siz[u]==1)f[u][1]=1;
}
void dfs2(int u,int fa){
    for(auto v:g[u]){
        if(v==fa)continue;
        for(int i=1;i<=siz[v];i++){
            int tot=0;
            for(int j=1;j<=siz[u];j++){
                (tot+=(f[u][j]-ff[v][j-1]+mod)%mod*(dp[u][j]+1)%mod)%=mod;
            }
            dp[v][i]=(tot+dp[u][i+1]*ff[v][i]%mod)%mod;
        }
        dfs2(v,u);
    }
}
void solve(){
    n=read();
    bool flag=0;
    for(int i=1;i<n;i++){
        int u,v;u=read();v=read();
        if(u!=i||v!=i+1)flag=1;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(!flag){
        puts("0");
        return;
    }
    memset(dp,0,sizeof dp);
    memset(f,0,sizeof f);
    memset(ff,0,sizeof ff);
    dfs(1,1);
    dfs2(1,1);
    int res=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=siz[i];j++){
            (res+=dp[i][j]*f[i][j]%mod)%=mod;
        }
    }
    cout<<res<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c=read(),T=read();
    for(int i=1;i<=5000;i++)inv[i]=ksm(i,mod-2);
    while(T--){
        for(int i=1;i<=n;i++)g[i].clear();
        solve();
    }
    return 0;
}