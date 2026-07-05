#include<bits/stdc++.h>
using namespace std;
#define N 5005
#define mod 998244353
#define ull unsigned long long

struct edge{
    int v,nxt;
}E[N<<1];

int head[N],n,res=0,siz[N],inv[N];
int f[N][N],dp[N][N],hh[N],g[N];

template<typename qwq>inline void inc(qwq &a,ull b){a+=b,(a>=mod)&&(a-=mod);}

inline ull ksm(ull a,int b){
    ull ret=1;
    for(;b;b>>=1,a=a*a%mod){
        if(b&1) ret=a*ret%mod;
    }
    return ret;
}

inline void modify(int u,int v){
    for(int j=0;j<=siz[u]+siz[v];j++){
        hh[j]=f[u][j],f[u][j]=0;
    }
    for(int j=0;j<=siz[u];j++){
        for(int k=1;k<=siz[v];k++){
            f[u][j+k]=(f[u][j+k]+1ull*hh[j]*dp[v][k])%mod;
        }
    }
}

inline void Rback(int u,int v){//roll back
    for(int j=0;j<=siz[u]+siz[v];j++){
        hh[j]=f[u][j],f[u][j]=0;
    }
    int p=g[v],x=ksm(dp[v][p],mod-2);
    for(int i=siz[u];i>=0;i--){//Gauss
        f[u][i]=1ull*hh[i+p]*x%mod;
        for(int j=1;j<p;j++){
            hh[i+j]=(hh[i+j]+1ull*(mod-f[u][i])*dp[v][j])%mod;
        }
    }
}

void dfs1(int u,int fa){
    f[u][0]=1,f[u][1]=0,siz[u]=1;
    for(int i=head[u],v,lst=0;i;lst=i,i=E[i].nxt){
        if((v=E[i].v)==fa){
            lst?E[lst].nxt=E[i].nxt:head[u]=E[i].nxt;
            continue;
        } 
        dfs1(v,u),modify(u,v),siz[u]+=siz[v];
    }
    for(int i=0;i<=siz[u];i++) dp[u][i]=0;
    for(int i=head[u],v;i;i=E[i].nxt){
        v=E[i].v,siz[u]-=siz[v],Rback(u,v);//roll back
        ull tmp=0,t=0;
        for(int j=1;j<=siz[v];j++){
            for(int k=0;k<=siz[u];k++){
                t=(t+1ull*f[u][k]*inv[j+k])%mod;
            }
            t=t*j%mod*dp[v][j]%mod,inc(dp[u][j+1],t);
            inc(tmp,t),t=0;
        }
        res=(res+(mod+1-tmp)*siz[v])%mod,modify(u,v),siz[u]+=siz[v];
    }
    siz[u]==1&&(dp[u][1]=1),g[u]=siz[u];
    while(dp[u][g[u]]==0) g[u]--;
}

void solve(){
    scanf("%d",&n),res=0;
    for(int i=1;i<=n;i++) head[i]=0;
    for(int i=1;i<n;i++){
        int u,v;scanf("%d%d",&u,&v);
        E[i<<1]={v,head[u]},head[u]=i<<1;
        E[i<<1|1]={u,head[v]},head[v]=i<<1|1;
    }
    dfs1(1,0),printf("%d\n",res);
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int tid,tcnt;scanf("%d%d",&tid,&tcnt),inv[1]=1;
    for(int i=2;i<N;i++) inv[i]=mod-1ull*(mod/i)*inv[mod%i]%mod;
    while(tcnt--) solve();
    return 0;
}