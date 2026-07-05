#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int N = 5e3+3;
const int mod = 998244353;

//bool ST;

int n,sz[N];
vector<int> g[N];
int dp[N][N],ans;

int cur[N],mn[N];
int f[N][N],nf[N][N];

void ad(int &x,int y){
    x+=y;
    if (x>=mod) x-=mod;
}

void add(int u,int x){
    // add the probs of subtree u
    int lim=cur[x]+sz[u];
    for (int i=cur[x]+1; i<=lim; i++) f[x][i]=0;
    for (int i=0; i<=lim; i++) nf[x][i]=0;
    for (int i=0; i<=cur[x]; i++){
        for (int j=1; j<=sz[u]; j++){
            ad(nf[x][i+j],1ll*dp[u][j]*f[x][i]%mod);
        }
    }
    for (int i=0; i<=lim; i++){
        f[x][i]=nf[x][i];
    }
    cur[x]=lim;
}

int iv[N+N],inv[N]; // inv of dp[u][1]

//bool ED;

void del(int u,int x){
    int lim=cur[x]-sz[u];
    for (int i=0; i<=lim; i++) nf[x][i]=0;
    for (int i=0; i<=lim; i++){
        nf[x][i]=f[x][i+mn[u]];
        for (int j=mn[u]+1; j<=sz[u] && i+mn[u]-j>=0; j++){
            ad(nf[x][i],mod-1ll*dp[u][j]*nf[x][i+mn[u]-j]%mod);
        }
        nf[x][i]=1ll*nf[x][i]*inv[u]%mod;
    }
    for (int i=0; i<=lim; i++){
        f[x][i]=nf[x][i];
    }
    for (int i=lim+1; i<=cur[x]; i++) f[x][i]=0;
    cur[x]=lim;
}

ll pw(ll x,ll y){
    ll res=1;
    while (y){
        if (y&1){
            res=res*x%mod;
        }
        x=x*x%mod;
        y>>=1;
    }
    return res;
}

void dfs(int u,int fa){
    sz[u]=1;
    if (g[u].size()==1 && fa){
        dp[u][1]=1;
        inv[u]=1;
        mn[u]=1;
        return;
    }
    cur[u]=0;
    for (int i=0; i<=n; i++){
        f[u][i]=nf[u][i]=0;
    }
    f[u][0]=1;
    for (auto v : g[u]){
        if (v==fa) continue;
        dfs(v,u);
        add(v,u);
        sz[u]+=sz[v];
    }
    for (auto v : g[u]){
        if (v==fa) continue;
        del(v,u);
        for (int i=1; i<=sz[v]; i++){
            for (int j=0; j<=cur[u]; j++){
                ll pr=1ll*dp[v][i]*f[u][j]%mod;
                ll hv=1ll*i*iv[i+j]%mod;
                ad(dp[u][i+1],1ll*pr*hv%mod);
                hv=(1+mod-hv)%mod;
                ad(ans,hv*pr%mod*sz[v]%mod);
            }
        }
        add(v,u);
    }
    for (int i=1; i<=sz[u]; i++){
        if (dp[u][i]){
            mn[u]=i;
            inv[u]=pw(dp[u][i],mod-2);
            break;
        }
    }
}

void solve(){
    cin>>n;
    for (int i=1; i<=n; i++){
        g[i].clear();
        for (int j=0; j<=n; j++){
            dp[i][j]=0;
        }
    }
    for (int i=1; i<n; i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    ans=0;
    dfs(1,0);
    cout<<ans<<"\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    //cout<<(&ST-&ED)/1024./1024.<<endl;
    int c,t;
    cin>>c>>t;
    iv[0]=1;
    for (int i=1; i<N+N; i++){
        iv[i]=pw(i,mod-2);
    }
    while (t--){
        solve();
    }
    return 0;
}

/*
- n,m,x,y
- open warnings
- memory limit and array bounds
*/