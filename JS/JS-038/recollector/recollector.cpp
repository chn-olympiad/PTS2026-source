#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const ll mod=998244353;
int CCFIloveyou,t,n,Sz[5005],sz[5005],mxd[5005],sn[5005],csz[5005];
int pre[5005][5005],suf[5005][5005],dp[5005][5005],inv[5005],f[5005],ans;
vector<int>con[5005];
void dfs(int u,int fa){
    Sz[u]=sz[u]=1,mxd[u]=0;
    for(int v:con[u])if(v!=fa)
        dfs(v,u),Sz[u]+=Sz[v],sz[u]+=mxd[v],mxd[u]=max(mxd[u],mxd[v]),(ans+=Sz[v])%=mod;
    int cnt=0;
    for(int v:con[u])if(v!=fa)sn[++cnt]=v;
    for(int i=0;i<=cnt+1;i++){
        csz[i]=0;
        for(int j=0;j<=sz[u];j++)pre[i][j]=suf[i][j]=0;
    }
    for(int j=0;j<=sz[u];j++)dp[u][j]=0;
    if(!cnt){dp[u][1]=mxd[u]=1;return ;}
    pre[0][0]=1;
    for(int i=1;i<=cnt;i++){
        int v=sn[i];
        for(int j=csz[i-1];~j;j--)for(int k=mxd[v];~k;k--)
            (pre[i][j+k]+=1ll*pre[i-1][j]*dp[v][k]%mod)%=mod;
        csz[i]=csz[i-1]+mxd[v];
    }
    suf[cnt+1][0]=1;
    for(int i=cnt;i;i--){
        int v=sn[i];
        for(int j=csz[cnt]-csz[i];~j;j--)for(int k=mxd[v];~k;k--)
            (suf[i][j+k]+=1ll*suf[i+1][j]*dp[v][k]%mod)%=mod;
    }
    for(int i=1;i<=cnt;i++){
        int v=sn[i];
        for(int j=0;j<=sz[u];j++)f[j]=0;
        for(int j=0;j<=csz[i-1];j++)if(pre[i-1][j])for(int k=0;k<=csz[cnt]-csz[i];k++)
            (f[j+k]+=1ll*pre[i-1][j]*suf[i+1][k]%mod)%=mod;
        for(int j=0;j<=mxd[v];j++)for(int k=0;k<=csz[cnt]-mxd[v];k++){
            int x=1ll*f[k]*dp[v][j]%mod*j%mod*inv[j+k]%mod;
            (dp[u][j]+=x)%=mod,(ans+=1ll*(mod-x)*Sz[v]%mod)%=mod;
        }
    }
    for(int j=sz[u];j;j--)dp[u][j]=dp[u][j-1];
    dp[u][0]=0;
    mxd[u]++;
}
ll qpow(ll x,ll y){
    if(!y)return 1;
    ll g=qpow(x,y>>1);
    if(y&1ll)return g*g%mod*x%mod;
    return g*g%mod;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&CCFIloveyou,&t);
    while(t--){
        scanf("%d",&n),ans=0;
        for(int i=1;i<=n;i++)con[i].clear();
        for(int i=1,u,v;i<n;i++)scanf("%d%d",&u,&v),con[u].push_back(v),con[v].push_back(u);
        for(int i=0;i<=n;i++)inv[i]=qpow(i,mod-2);
        dfs(1,0);
        printf("%d\n",ans);
    }
}
