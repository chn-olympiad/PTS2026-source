#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5,mod=998244353;
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=1ll*a*res%mod;
        b>>=1;a=1ll*a*a%mod;
    }return res;
}
int iv[N];
int dp[N][N],p[N][N];
vector<int>G[N];
int n;
int siz[N];
int f[N],g[N];
int tmpf[N],tmpg[N],ff[N],gg[N];
inline void chk(int&x,int y){
    (x+=y)>=mod&&(x-=mod);
}
void del(vector<int>&vec,int x){
    vector<int>res;
    for(int i:vec)if(i^x)res.push_back(i);
    vec=res;
}
int ivv[N];
void dfs(int x,int fa){
    siz[x]=1;
    del(G[x],fa);
    if(!G[x].size()){
        dp[x][1]=0,p[x][1]=1;
        return;
    }
    sort(G[x].begin(),G[x].end(),[](int x,int y){return siz[x]<siz[y];});
    for(int i:G[x])dfs(i,x);
    int l=G[x].size();
    memset(f,0,sizeof(f));
    memset(g,0,sizeof(g));
    f[0]=1;
    g[0]=0;
    for(int i:G[x]){
        memcpy(tmpf,f,sizeof(f));
        memcpy(tmpg,g,sizeof(g));
        memset(f,0,sizeof(f));
        memset(g,0,sizeof(g));
        for(int j=0;j<=siz[x];j++)if(tmpf[j])for(int k=0;k<=siz[i];k++)if(p[i][k]){
            chk(f[j+k],1ll*tmpf[j]*p[i][k]%mod);
            chk(g[j+k],(1ll*tmpf[j]*dp[i][k]+1ll*tmpg[j]*p[i][k])%mod);
        }
        siz[x]+=siz[i];
    }
    int y=G[x].back();
    for(int i=1;i<=siz[y];i++)for(int j=0;j<=siz[x]-siz[y];j++){
        int P=1ll*p[y][i]*tmpf[j]%mod*iv[i+j]%mod*i%mod;
        chk(p[x][i+1],P),chk(dp[x][i+1],1ll*iv[i+j]*i%mod*(1ll*p[y][i]*tmpg[j]%mod+1ll*dp[y][i]*tmpf[j]%mod)%mod);
        chk(dp[x][i+1],1ll*P*siz[y]%mod);
    }
    for(int i:G[x])if(i^y){
        memset(tmpf,0,sizeof(tmpf));
        memset(tmpg,0,sizeof(tmpg));
        memcpy(ff,f,sizeof(ff));
        memcpy(gg,g,sizeof(gg));
        int mn=0;
        while(!p[i][mn])mn++;
        int ivv=qpow(p[i][mn],mod-2);
        for(int j=1;j<=siz[x]-siz[i];j++){
            tmpf[j]=1ll*ff[j+mn]*ivv%mod;
            tmpg[j]=(gg[j+mn]+mod-1ll*tmpf[j]*dp[i][mn]%mod)*ivv%mod;
            for(int k=mn;k<=siz[i];k++){
                chk(ff[j+k],mod-1ll*tmpf[j]*p[i][k]%mod);
                chk(gg[j+k],mod-(1ll*tmpf[j]*dp[i][k]+1ll*tmpg[j]*p[i][k])%mod);
            }
        }
        for(int j=1;j<=siz[i];j++)for(int k=0;k<=siz[x]-siz[i];k++){
            int P=1ll*p[i][j]*tmpf[k]%mod*iv[j+k]%mod*j%mod;
            chk(p[x][j+1],P),chk(dp[x][j+1],1ll*iv[j+k]*j%mod*(1ll*p[i][j]*tmpg[k]%mod+1ll*dp[i][j]*tmpf[k]%mod)%mod);
            chk(dp[x][j+1],1ll*P*siz[i]%mod);
        }
    }
}
int solve(){
    scanf("%d",&n);
    memset(dp,0,sizeof(dp));
    memset(p,0,sizeof(p));
    for(int i=1;i<=n;i++)G[i].clear();
    for(int i=1,u,v;i<n;i++)scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
    for(int i=1;i<=n;i++)iv[i]=qpow(i,mod-2);
    dfs(1,0);
    int ans=0;
    for(int i=2;i<=n;i++)chk(ans,siz[i]);
    for(int i=1;i<=n;i++)chk(ans,mod-dp[1][i]);
    printf("%d\n",ans);
    return 0;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int t;scanf("%*d%d",&t);
    while(t--)solve();
    return 0;
}