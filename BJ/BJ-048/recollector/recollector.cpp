// Will I win?
#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define pii pair<int,int>
#define vint vector<int>
#define vpii vector<pii>
#define rep(i,a,b,c)    for(int i=(a);i<=(b);i+=(c))
#define per(i,a,b,c)    for(int i=(a);i>=(b);i-=(c))
using namespace std;
bool Mbe;

const int maxn=5020;
const int inf=(sizeof(int)==4?0x3f3f3f3f:0x3f3f3f3f3f3f3f3f);
const int mod=998244353;

struct BIT{
    int a[maxn],n;
    inline int lb(int x){   return x&(-x);}
    inline void padd(int p,int x){   p++;while(p<=n){    a[p]+=x;p+=lb(p);}}
    inline int qsum(int p){         int ans=0;p++;while(p){ ans+=a[p];p-=lb(p);}return ans;}
};
inline int fpow(int x,int y){
    int rt=1;
    for(;y;y>>=1,x=1ll*x*x%mod) if(y&1) rt=1ll*rt*x%mod;
    return rt;
}inline int inv(int x){ return fpow(x,mod-2);}

vint adj[maxn];
int f[maxn][maxn],g[maxn],sz[maxn],pr[maxn],tmp[maxn],tmp2[maxn],iv[maxn];

void dfs(int u,int fa){
    sz[u]=1;
    for(auto v:adj[u])  if(v!=fa)   dfs(v,u);
    // memset(g,0,sizeof(g));memset(tmp,0,sizeof(tmp));memset(tmp2,0,sizeof(tmp2));
    if(adj[u].size()==1 && fa){    f[u][1]=1;return ;}
    g[0]=1;g[1]=0;
    for(auto v:adj[u])  if(v!=fa){
        rep(i,0,sz[u]+sz[v],1)  tmp[i]=0;
        per(i,sz[u],0,1)   if(g[i]) rep(j,1,sz[v],1)    (tmp[i+j]+=g[i]*f[v][j])%=mod;
        rep(i,0,sz[u]+sz[v],1)  g[i]=tmp[i];
        sz[u]+=sz[v];
    }
    for(auto v:adj[u])  if(v!=fa){
        rep(i,0,sz[u],1)    tmp2[i]=g[i];
        sz[u]-=sz[v];
        rep(i,0,sz[u]+sz[v],1)  tmp[i]=g[i],g[i]=0;
        per(i,sz[u],0,1){
            (g[i]=tmp[i+sz[v]]*inv(f[v][sz[v]]))%=mod;
            if(g[i])    rep(j,1,sz[v],1)    (tmp[i+j]-=g[i]*f[v][j])%=mod;
        }
        rep(i,0,sz[u],1)   if(g[i]) rep(j,1,sz[v],1){
            int coef=g[i]*f[v][j]%mod*j%mod*iv[i+j];
            (f[u][j+1]+=coef)%=mod;
            (pr[v]+=coef)%=mod;
        }
        rep(i,0,sz[u]+sz[v],1)  g[i]=tmp2[i];
        sz[u]+=sz[v];
    }
    while(!f[u][sz[u]]) sz[u]--;
}
void dfs2(int u,int fa){
    for(auto v:adj[u])  if(v!=fa)    (pr[v]+=pr[u])%=mod,dfs2(v,u);
}

void solve(){
    int n;cin>>n;
    rep(i,1,n,1)    rep(j,0,n,1)    f[i][j]=0;
    rep(i,1,n,1)    adj[i].clear(),pr[i]=0;
    rep(i,2,n,1){
        int u,v;cin>>u>>v;adj[u].pb(v);adj[v].pb(u);
    }
    dfs(1,0);
    rep(i,1,n,1)    pr[i]=1-pr[i];pr[1]=0;
    dfs2(1,0);
    int ans=0;
    // rep(i,1,n,1)    rep(j,0,n,1)    cerr<<f[i][j]<<" \n"[j==n];
    rep(i,1,n,1)    ans+=pr[i];ans%=mod;
    ans+=mod;ans%=mod;
    cout<<ans<<'\n';
    // rep(i,1,n,1)
}

bool Med;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cerr<<"Used:"<<fixed<<setprecision(2)<<(&Mbe-&Med)/1048576.0<<'\n';
    int c,T;cin>>c>>T;
    rep(i,0,maxn-1,1)   iv[i]=inv(i);
    while(T--)  solve();
    return 0;
}