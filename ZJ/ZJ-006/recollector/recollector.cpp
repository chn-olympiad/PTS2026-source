#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
inline int qpow(int x,int b){
    int v=1;
    while(b){
        if(b&1) v=v*x%mod;
        x=x*x%mod;
        b>>=1;
    }
    return v;
}
inline int read(){
    int w=0;char ch=getchar();
    while(!isdigit(ch)) ch=getchar();
    while(isdigit(ch)) w=w*10+ch-'0',ch=getchar();
    return w;
}
const int N=5005;
int t,n;
int dp[N][N];
int sz[N];
int f[N],g[N],h[N];
vector<int> tr[N];
int ans;
int smn[N],sinv[N];
void dfs(int x,int fa){
    for(int y:tr[x]) if(y!=fa) dfs(y,x);
    memset(f,0,sizeof(f));
    sz[x]=0;
    f[0]=1;
    for(int y:tr[x]){
        if(y==fa) continue;
        memset(g,0,sizeof(int)*(sz[x]+1));
        for(int i=0;i<=sz[x];i++){
            for(int j=smn[y];j<=sz[y];j++){
                g[i+j]=(g[i+j]+f[i]*dp[y][j])%mod;
            }
        }
        sz[x]+=sz[y];
        for(int i=0;i<=sz[x];i++) f[i]=g[i],g[i]=0;
    }
    if(!f[0]){
        smn[x]=1e9;
        for(int y:tr[x]){
            if(y==fa) continue;
            int len=sz[x]-sz[y];
            for(int i=0;i<=sz[x];i++) g[i]=f[i],h[i]=0;
            int mn=smn[y];
            int inv=qpow(dp[y][mn],mod-2);
            for(int i=0;i<=len;i++){
                h[i]=g[i+mn]*inv%mod;
                for(int j=mn;j<=sz[y];j++){
                    g[i+j]=(g[i+j]-dp[y][j]*h[i]%mod+mod)%mod;
                }
                for(int j=mn;j<=sz[y];j++){
                    int base=h[i]*dp[y][j]%mod*j%mod*sinv[i+j]%mod;
                    if(!base) continue;
                    // printf("CK %d %d %d %d\n",x,y,j,base);
                    dp[x][j+1]=(dp[x][j+1]+base)%mod;
                    ans=(ans+base*len)%mod;
                    // printf("forans %d\n",base*len%mod);
                }
            }
            smn[x]=min(smn[x],mn+1);
        }
    }else{
        dp[x][1]=1;
        smn[x]=1;
    }
    sz[x]++;
    // printf("nwis %d %d\n",x,sz[x]);
    // for(int i=0;i<=sz[x];i++) printf("%d ",f[i]);puts("");
    // for(int i=0;i<=sz[x];i++) printf("%d ",dp[x][i]);puts("");
}
void solve(){
    ans=0;
    for(int i=1;i<=n;i++) sinv[i]=qpow(i,mod-2);
    dfs(1,0);
    printf("%lld\n",ans);
}
main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    read();t=read();
    while(t--){
        n=read();
        for(int i=1;i<n;i++){
            int u=read(),v=read();
            tr[u].push_back(v);
            tr[v].push_back(u);
        }
        solve();
        for(int i=1;i<=n;i++){
            tr[i].clear();
        }
        memset(dp,0,sizeof(dp));
    }
}