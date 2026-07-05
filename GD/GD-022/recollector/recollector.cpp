#include<bits/stdc++.h>
#define ll long long
#define eb emplace_back
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)

using namespace std;

const int N=5010,mod=998244353;
int n,h[N],mn[N],son[N];ll iv[N],sz[N],ans;
vector<int> G[N];
bool __st;
ll f[N][N],g[N],H[N];
ll qp(ll a,ll b){
    ll r=1;
    for(;b;b>>=1,a=a*a%mod)if(b&1) r=r*a%mod;
    return r;
}
void dfs(int u,int fa){
    sz[u]=1; mn[u]=1e9;
    if(G[u].size()==1&&fa){
        f[u][1]=1;
        h[u]=mn[u]=1;
        return;
    }
    for(int v:G[u])if(v^fa){
        dfs(v,u);sz[u]+=sz[v];
        h[u]=max(h[u],h[v]+1);
        mn[u]=min(mn[u],mn[v]+1);
        if(h[v]>h[son[u]]) son[u]=v;
    }
    int s=0,sum=0;
    g[0]=1;
    for(int v:G[u])if(v^fa){
        sum+=mn[v];
        rep(i,0,s)rep(j,mn[v],h[v]) (H[i+j-mn[v]]+=g[i]*f[v][j])%=mod;
        s+=h[v]-mn[v];
        rep(i,0,s) g[i]=H[i],H[i]=0;
    }
    for(int v:G[u])if(v!=fa&&v!=son[u]){
        ll I=qp(f[v][mn[v]],mod-2);
        rep(i,0,s){
            H[i]=g[i];
            rep(j,1,min(h[v]-mn[v],i)) (H[i]-=H[i-j]*f[v][j+mn[v]])%=mod;
            H[i]=(H[i]+mod)*I%mod;
        }
        rep(i,mn[v],h[v])rep(j,0,s-h[v]+mn[v]){
            ll p=iv[i+j+sum-mn[v]]*i%mod;
            ll t=H[j]*f[v][i]%mod*p%mod;
            (f[u][i+1]+=t)%=mod;
            (ans+=t*(sz[u]-1-sz[v]))%=mod;
        }
        rep(i,0,s) H[i]=0;
    }
    rep(i,0,s) g[i]=0;
    s=0;g[0]=1;
    for(int v:G[u])if(v!=fa&&v!=son[u]){
        rep(i,0,s)rep(j,mn[v],h[v]) (H[i+j-mn[v]]+=g[i]*f[v][j])%=mod;
        s+=h[v]-mn[v];
        rep(i,0,s) g[i]=H[i],H[i]=0;
    }
    int v=son[u];
    rep(i,mn[v],h[v])rep(j,0,s){
        ll p=iv[i+j+sum-mn[v]]*i%mod;
        ll t=g[j]*f[v][i]%mod*p%mod;
        (f[u][i+1]+=t)%=mod;
        (ans+=t*(sz[u]-1-sz[v]))%=mod;
    }
    rep(i,0,s) g[i]=0;
}
bool __ed;
void Apeiria(){
    rep(i,1,n){
        rep(j,0,n) f[i][j]=0;
        G[i].clear();sz[i]=son[i]=h[i]=mn[i]=0;
    }
    ans=0;
    cin>>n;
    iv[1]=1;
    rep(i,2,n) iv[i]=iv[mod%i]*(mod-mod/i)%mod;
    rep(i,2,n){
        int u,v;cin>>u>>v;
        G[u].eb(v);G[v].eb(u);
    }
    dfs(1,0);
    cout<<ans<<'\n';
}
signed main(){
    // freopen("data.in","r",stdin);
    // freopen("data.out","w",stdout);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int c,T;cin>>c>>T;
    rep(i,1,T) Apeiria();
    // cerr<<'\n'<<clock()<<'\n'<<(&__st-&__ed)/1024./1024;
    return 0;
}
