#include<cstdio>
#include<algorithm>
#define N 5005
using namespace std;

constexpr int mod=998244353;
inline void add(int &x,long long y) {x=(x+y)%mod;}
int cxk,T,n,l[N],siz[N],f[N][N],g[N],G[N],h[N],H[N],dp[N];
int inv[N];
int tot,head[N],nxt[N*2],ver[N*2];
int qpow(long long x,int y) {
    int res=1;
    for(;y;y>>=1) {
        if(y&1) res=res*x%mod;
        x=x*x%mod;
    }
    return res;
}
void init(int n) {
    for(int i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
}
void insert(int x,int y) {
    ver[++tot]=y,nxt[tot]=head[x],head[x]=tot;
}
void dfs(int x,int fa) {
    int c=0; l[x]=siz[x]=1;
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        dfs(y,x),c++,l[x]=max(l[x],l[y]+1),siz[x]+=siz[y];
    }
    if(c==0) {
        f[x][1]=1;
        return;
    }
    int s=0; g[0]=1;
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        for(int u=0;u<=s;u++) {
            for(int v=1;v<=l[y];v++) {
                add(h[u+v],1ll*g[u]*f[y][v]);
                add(H[u+v],1ll*G[u]*f[y][v]);
                add(H[u+v],1ll*g[u]*f[y][v]%mod*siz[y]%mod*v);
            }
        }
        s+=l[y];
        for(int u=0;u<=s;u++) g[u]=h[u],G[u]=H[u],h[u]=H[u]=0;
    }
    for(int u=1;u<=s;u++) add(dp[x],1ll*G[u]*inv[u]);
    for(int u=0;u<=s;u++) g[u]=G[u]=0;
    for(int k=1;k<=l[x];k++) {
        int s=0; g[0]=1;
        for(int i=head[x],y;i;i=nxt[i]) {
            if((y=ver[i])==fa) continue;
            for(int u=0;u<=s;u++) {
                for(int v=1;v<=l[y];v++) {
                    add(h[u+v],1ll*g[u]*f[y][v]);
                    add(H[u+v],1ll*G[u]*f[y][v]);
                    if(v==k-1) {
                        add(H[u+v],1ll*g[u]*f[y][v]%mod*v);
                    }
                }
            }
            s+=l[y];
            for(int u=0;u<=s;u++) g[u]=h[u],G[u]=H[u],h[u]=H[u]=0;
        }
        for(int u=1;u<=s;u++) add(f[x][k],1ll*G[u]*inv[u]);
        for(int u=0;u<=s;u++) g[u]=G[u]=0;
    }
}
int main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&cxk,&T);
    XJX:while(T--) {
        for(int i=1;i<=n;i++) {
            dp[i]=head[i]=0;
            for(int j=1;j<=n;j++) f[i][j]=0;
        }
        tot=0;
        scanf("%d",&n),init(n);
        for(int i=1,x,y;i<n;i++)
            scanf("%d%d",&x,&y),insert(x,y),insert(y,x);
        dfs(1,0);
        int ans=0;
        for(int i=2;i<=n;i++) add(ans,siz[i]);
        for(int i=1;i<=n;i++) add(ans,-dp[i]+mod);
        printf("%d\n",ans);
    }
    return 0;
}