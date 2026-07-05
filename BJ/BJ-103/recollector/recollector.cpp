#include<bits/stdc++.h>
// #define int long long
#define hh(i,a,b) for(int i=a;i<=b;++i)
#define reb(i,n) hh(i,0,n-1)
#define re0(i,n) hh(i,0,n)
#define lob(i,n) for(int i=n;i>=0;--i)
#define pb push_back
#define rep(i,n) for(int i=1;i<=n;++i)
#define FILE(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
using namespace std;
const int N=5005,mod=998244353;
double Time(){
    return 1.*clock()/CLOCKS_PER_SEC;
}
void Add(int&a,int b){
    a+=b;if(a>=mod)a-=mod;
}
void Del(int&a,int b){
    a-=b;
    if(a<0)a+=mod;
}
int qp(int a,int b=mod-2){
    int s=1;
    for(;b;b>>=1,(a=1ll*a*a%mod))if(b&1)s=1ll*a*s%mod;
    return s;
}
bool __st;
int dp[N][N],g[N][N],tmp[N],rzz[N],n,sz[N],ans,d[N],bfr[N],bbk[N];
int inv[N],ivc;
vector<int>G[N];
bool __ed;
void init(){
    inv[1]=1;
    hh(i,2,5000)inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
}
void dfs(int u,int fa){
    d[u]=1;sz[u]=1;
    for(int v:G[u]){
        if(v==fa)continue;
        dfs(v,u);d[u]=max(d[v]+1,d[u]);sz[u]+=sz[v];
    }
    if(sz[u]==1)dp[u][1]=1;
    g[0][0]=1;
    int tot=0,s=0;
    for(int v:G[u]){
        if(v==fa)continue;
        ++tot;bfr[v]=tot;
        re0(l,s)
        rep(now,d[v])
        Add(g[tot][l+now],1ll*g[tot-1][l]*dp[v][now]%mod);
        s+=d[v];
    }
    int all=tot;
    // b[tot+1][0]=1;s=0;
    // lob(i,G[u].size()-1){
    //     int v=G[u][i];
    //     if(v==fa)continue;
    //     re0(l,s)
    //     rep(now,d[v])
    //     Add(b[tot][l+now],1ll*b[tot+1][l]*dp[v][now]%mod);
    //     s+=d[v];
    //     --tot;
    // }
    int sum=s,sall=s;s=0;
    for(int v:G[u]){
        if(v==fa)continue;
        sum-=d[v];
        re0(xd,sall)rzz[xd]=g[all][xd];
        ivc=qp(dp[v][d[v]]);
        lob(i,sall){
            if(i<d[v])continue;
            int k=1ll*ivc*rzz[i]%mod;
            rep(lenv,d[v])Del(rzz[i-(d[v]-lenv)],1ll*k*dp[v][lenv]%mod);
            tmp[i-d[v]]=k;
        }
        // re0(l,s)
        // re0(r,sum)
        // Add(tmp[l+r],1ll*g[bfr[v]-1][l]*b[bfr[v]+1][r]%mod);
        re0(lol,s+sum)
        rep(lenv,d[v]){
            int prb=1ll*tmp[lol]*dp[v][lenv]%mod*inv[lenv+lol]%mod*lenv%mod;
            Add(ans,1ll*prb*(sz[u]-1-sz[v])%mod),
            Add(dp[u][lenv+1],prb);
        }
        re0(lol,s+sum)tmp[lol]=0;
        s+=d[v];
    }
    g[0][0]=0;//=b[all+1][0]=0;
    s=0;
    for(int v:G[u]){
        if(v==fa)continue;
        s+=d[v];
        re0(j,s)g[bfr[v]][j]=0;
    }
    while(!dp[u][d[u]]&&d[u])--d[u];
    // s=0;
    // lob(i,G[u].size()-1){
    //     int v=G[u][i];
    //     if(v==fa)continue;
    //     s+=d[v];
    //     re0(l,s)b[bfr[v]][l]=0;
    // }
}
int solve(){
    cin>>n;ans=0;
    rep(i,n-1){
        int u,v;cin>>u>>v;
        G[u].pb(v);G[v].pb(u);
    }
    dfs(1,0);
    cout<<ans<<"\n";
    rep(u,n)re0(x,d[u])
    dp[u][x]=0;
    rep(i,n)G[i].clear();
    // cerr<<d[1]<<"\n";
    return 0;
}
main(){
    FILE("recollector");
    init();
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int c,T=1;
    cin>>c>>T;
    while(T--)solve();
    // cerr << Time() << "\n";
    return 0;
}