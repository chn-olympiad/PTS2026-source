#include<iostream>
#include<algorithm>
#include<vector>

#define int long long

using namespace std;

const int lim=1e6;
const int mod=998244353;

static inline void Mod(int &x){if(x>=mod)x-=mod;}
static inline int qpow(int a,int b){
    int ret=1;
    while(b){
        if(b&1)
            ret=ret*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ret;
}
int fac[lim+5];
int invfac[lim+5];
int inv[lim+5];

int n;
vector<int>vec[5005];

int f[5005][5005];
int g[5005][5005];
int h[5005][5005];
int dp[5005];
int dep[5005];
int siz[5005];
int mxdep[5005];
int ans;
static inline void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    vector<int>son;
    son.push_back(0);
    mxdep[u]=0;
    siz[u]=1;
    int s=0;
    for(auto v:vec[u]){
        if(v==fa)
            continue;
        dfs(v,u);
        siz[u]+=siz[v];
        son.push_back(v);
        mxdep[u]=max(mxdep[u],mxdep[v]);
        s+=mxdep[v];
    }
    ++mxdep[u];
    if(son.size()==1){
        f[u][1]=1;
        return;
    }
    for(int i=0;i<=(int)son.size();++i)
        for(int j=0;j<=s;++j)
            g[i][j]=h[i][j]=0;
    int m=(int)son.size()-1;
    g[0][0]=1;
    h[m+1][0]=1;
    s=0;
    for(int i=1;i<=m;++i){
        int v=son[i];
        s+=mxdep[v];
        for(int j=0;j<=mxdep[v];++j){
            for(int k=s;k>=j;--k){
                Mod(g[i][k]+=g[i-1][k-j]*f[v][j]%mod);
            }
        }
    }
    s=0;
    for(int i=m;i;--i){
        int v=son[i];
        s+=mxdep[v];
        for(int j=0;j<=mxdep[v];++j){
            for(int k=s;k>=j;--k){
                Mod(h[i][k]+=h[i+1][k-j]*f[v][j]%mod);
            }
        }
    }
    for(int i=0;i<=mxdep[u];++i)
        f[u][i]=0;
    for(int i=1;i<(int)son.size();++i){
        int v=son[i];
        for(int j=0;j<=s;++j)
            dp[j]=0;
        for(int x=0;x<=s;++x)
            for(int y=0;x+y<=s;++y)
                Mod(dp[x+y]+=g[i-1][x]*h[i+1][y]%mod);
        for(int j=2;j<=mxdep[v]+1;++j){
            for(int x=j+m-2;x<=s;++x){
                Mod(f[u][j]+=f[v][j-1]*(j-1)%mod*inv[x]%mod*dp[x-(j-1)]%mod);
            }
        }
        int p=0;
        for(int j=1;j<=mxdep[v];++j){
            for(int x=j+m-1;x<=s;++x){
                Mod(p+=j*f[v][j]%mod*inv[x]%mod*dp[x-j]%mod);
            }
        }
        Mod(ans+=(1-p+mod)*siz[v]%mod);
    }
    // cerr<<u<<": ";
    // for(int i=2;i<=mxdep[u];++i)
    //     cerr<<f[u][i]<<' ';
    // cerr<<endl;
}

static inline void solve(){
    cin>>n;
    for(int i=1;i<=n;++i)
        vec[i].clear();
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        vec[u].push_back(v);
        vec[v].push_back(u);
    }
    ans=0;
    dfs(1,0);
    cout<<ans<<'\n';
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    fac[0]=invfac[0]=1;
    for(int i=1;i<=lim;++i)
        fac[i]=fac[i-1]*i%mod;
    invfac[lim]=qpow(fac[lim],mod-2);
    for(int i=lim;i>1;--i)
        invfac[i-1]=invfac[i]*i%mod;
    for(int i=1;i<=lim;++i)
        inv[i]=invfac[i]*fac[i-1]%mod;
    int _id,T;
    cin>>_id>>T;
    while(T--)
        solve();
    return 0;
}