#include<bits/stdc++.h>
using namespace std;
const int N=5009;
long long C,T,n,u,v,tot,ans,in[N],h[N],ver[N<<1],nxt[N<<1],sz[N],c[N],d[N],f[N][N],g[N][N],tt[N];
const long long mod=998244353;
long long qp(long long aa){
    long long bb=mod-2,cc=1;
    while(bb){
        if(bb&1)cc=cc*aa%mod;
        bb>>=1;
        aa=aa*aa%mod;
    }
    return cc;
}
void dfs(int x,int fa){
    sz[x]=1;
    d[x]=0;
    c[x]=0;
    int la=0;
    for(int i=h[x];i;i=nxt[i]){
        if(ver[i]==fa)continue;
        int y=ver[i];
        dfs(y,x);
        sz[x]+=sz[y];
        for(int j=0;j<=d[x]+d[y];j++)g[y][j]=0;
        for(int j=0;j<=d[x];j++){
            for(int k=1;k<=d[y];k++){
                g[y][j+k]=(g[y][j+k]+g[la][j]*f[y][k])%mod;
            }
        }
        la=y;
        d[x]+=d[y];
        c[x]=max(c[x],d[y]);
    }
    for(int i=0;i<=c[x]+1;i++)f[x][i]=0;
    for(int i=h[x];i;i=nxt[i]){
        if(ver[i]==fa)continue;
        int y=ver[i];
        long long l=0;
        while(!f[y][l])l++;
        long long mm=qp(f[y][l]);
        for(int j=0;j<l;j++)tt[j]=0;
        for(int j=l;j<=d[x]-d[y]+l;j++){
            tt[j]=g[la][j];
            for(int k=max(0ll,j-d[y]);k<j-l;k++){
                tt[j]=(tt[j]-tt[k]*f[y][j-k])%mod;
            }
            tt[j-l]=tt[j]*mm%mod;
        }
        for(int j=1;j<=d[y];j++){
            for(int k=0;k<=d[x]-d[y];k++){
                long long ttt=f[y][j]*tt[k]%mod*j%mod*in[j+k]%mod;
                f[x][j+1]=(f[x][j+1]+ttt)%mod;
                ans=(ans-sz[y]*ttt)%mod;
            }
        }
    }
    d[x]=c[x]+1;
    if(sz[x]==1){
        f[x][1]=1;
    }
    ans=(ans+sz[x])%mod;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%lld%lld",&C,&T);
    n=5000;
    in[1]=1;
    for(int i=2;i<=n;i++)in[i]=(mod-mod/i)*in[mod%i]%mod;
    while(T--){
        scanf("%lld",&n);
        for(int i=1;i<=n;i++)h[i]=0;
        tot=0;
        for(int i=1;i<n;i++){
            scanf("%lld%lld",&u,&v);
            tot++;
            nxt[tot]=h[u];
            ver[tot]=v;
            h[u]=tot;
            tot++;
            nxt[tot]=h[v];
            ver[tot]=u;
            h[v]=tot;
        }
        ans=0;
        g[0][0]=1;
        dfs(1,0);
        ans=(ans-sz[1]+mod*2)%mod;
        printf("%lld\n",ans);
    }
    return 0;
}
