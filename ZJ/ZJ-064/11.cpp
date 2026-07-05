#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
const int N=5005;
const int mod=998244353;
struct mint{
    int x;
    // mint(){
    //     x=0;
    // }
    mint(int v=0){
        x=v;
    }
    inline mint operator +(const mint &o) const{
        return ((x+o.x)>=mod?x+o.x-mod:x+o.x);
    }
    inline mint operator -(const mint &o) const{
        return ((x>=o.x)?x-o.x:x-o.x+mod);
    }
    inline mint operator *(const mint &o) const{
        return (1ll*x*o.x)%mod;
    }
    inline mint operator +(const int &o) const{
        return ((x+o)>=mod?x+o-mod:x+o);
    }
    inline mint operator -(const int &o) const{
        return ((x>=o)?x-o:x-o+mod);
    }
    inline mint operator *(const int &o) const{
        return ((1ll*x*o)%mod);
    }
};
inline mint fp(mint x,int y){
    mint res=1;
    while(y){
        if(y&1) res=res*x;
        x=x*x,y>>=1;
    }
    return res;
}
int tid,n,sz[N],fat[N];
mint dp[N][N],iv[N],s[N],h[N],f[N],res[N];
vector<int> g[N];
void dfs(int u,int fa){
    dp[u][0]=1,sz[u]=1,fat[u]=fa;
    for(int v:g[u]){
        if(v==fa) continue;
        dfs(v,u);
        for(int i=0;i<sz[u]+sz[v];i++) h[i]=0;
        for(int i=0;i<sz[u];i++) for(int j=0;j<=sz[v];j++){
            h[i+j]=h[i+j]+dp[u][i]*dp[v][j];
        }
        sz[u]+=sz[v];
        for(int i=0;i<sz[u];i++) dp[u][i]=h[i];
    }
    //for(int i=0;i<sz[u];i++) printf("sum:%d %d %d\n",u,i,dp[u][i].x);
    for(int i=0;i<=n;i++) s[i]=0;
    bool son=0;
    for(int v:g[u]){
        if(v==fa) continue;
        son=1;
        for(int i=0;i<=sz[u];i++) h[i]=dp[u][i];
        sz[u]-=sz[v];
        int pos=0;
        for(int i=sz[v];i;i--) if(dp[v][i].x) pos=i;
        if(pos){
            mint idp=fp(dp[v][pos],mod-2);
            for(int i=0;i<sz[u];i++){
                f[i]=h[i+pos]*idp;
                //printf("f:%d %d %d\n",v,i,f[i].x);
                for(int j=1;j<=sz[v];j++) h[i+j]=h[i+j]-f[i]*dp[v][j];
            }
            for(int i=0;i<sz[u];i++) for(int j=1;j<=sz[v];j++){
                mint p=f[i]*dp[v][j]*iv[i+j]*j;
                res[v]=res[v]+p;
                //printf("p:%d %d %d %d\n",v,i,j,p.x);
                s[j+1]=s[j+1]+p;
            }    
        }
        sz[u]+=sz[v];
    }
    if(!son) s[1]=1;
    for(int i=0;i<=n;i++) dp[u][i]=s[i];
    //for(int i=1;i<=sz[u];i++) printf("dp:%d %d %d\n",u,i,s[i].x);
}
void sol(){
    scanf("%d",&n);
    int u,v;
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        g[u].eb(v),g[v].eb(u);
    }
    for(int i=1;i<=n;i++) iv[i]=fp(i,mod-2);
    dfs(1,0);
    mint ans=0;
    for(int i=2;i<=n;i++){
        int u=i;
        while(u>1){
            ans=ans+(mod+1-res[u].x);
            u=fat[u];
        }
    }
    printf("%d\n",ans.x);
    for(int i=0;i<=n;i++) res[i]=0;
    for(int i=1;i<=n;i++) g[i].clear();
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) dp[i][j]=0;
}
int main(){
    freopen("recollector.in","r",stdin);
    //freopen("recollector.out","w",stdout);
    int T=1;
    scanf("%d%d",&tid,&T);
    while(T--) sol();
    return 0;
}