#include<bits/stdc++.h>

#define int long long

const int N=5005;
const int mod=998244353;

int T,n;
std::vector<int> g[N];

int f[N][N];
int h[N][N];
int tmp[N];
int val[N];
int ans;

int sz[N];
int dep[N],mxd[N],ls[N];
int fac[N],ifac[N],iv[N];

int fpow(int a,int b){
    int r=1; for(;b;b>>=1,a=a*a%mod) if(b&1) r=r*a%mod;
    return r;
}
int inv(int x){ return fpow(x,mod-2); }

void dfs(int u,int fa){
    sz[u]=1;
    mxd[u]=dep[u];
    ls[u]=0;
    for(int v:g[u]){ if(v==fa) continue;
        dep[v]=dep[u]+1;
        dfs(v,u); sz[u]+=sz[v];
        mxd[u]=std::max(mxd[u],mxd[v]);
        if(mxd[v]>mxd[ls[u]]) ls[u]=v;
    }
    return;
}

void solve(int u,int fa){
    if(g[u].size()==1&&u!=1){
        f[u][1]=1;
        return;
    }
    h[u][0]=1;
    int sm=0;
    for(int v:g[u]){ if(v==fa) continue;
        if(v==ls[u]) continue;
        solve(v,u);
        int mxv=mxd[v]-dep[v]+1;
        for(int x=0;x<=mxv+sm;x++) tmp[x]=0;
        for(int x=1;x<=mxv;x++){
            for(int y=0;y<=sm;y++){
                tmp[x+y]+=f[v][x]*h[u][y];
                tmp[x+y]%=mod;
            }
        }
        for(int x=0;x<=mxv+sm;x++) h[u][x]=tmp[x];
        sm+=mxv;
    }
    solve(ls[u],u);

    int mxv=mxd[ls[u]]-dep[ls[u]]+1;

    for(int x=1;x<=mxv;x++){
        for(int y=0;y<=sm;y++){
            int p=(f[ls[u]][x]*h[u][y])%mod;
            int t=x*iv[x+y]; t%=mod;
            f[u][x+1]+=p*t; f[u][x+1]%=mod;
            ans+=(p*(mod+1-t))%mod*sz[ls[u]]; ans%=mod;
        }
    }
    
    for(int x=0;x<=mxv+sm;x++) tmp[x]=0;
    for(int x=1;x<=mxv;x++){
        for(int y=0;y<=sm;y++){
            tmp[x+y]+=f[ls[u]][x]*h[u][y];
            tmp[x+y]%=mod;
        }
    }
    sm+=mxv; for(int x=0;x<=sm;x++) h[u][x]=tmp[x];

    for(int v:g[u]){
        if(v==fa||v==ls[u]) continue;
        int mxv=mxd[v]-dep[v]+1;
        for(int y=0;y<=sm;y++) val[y]=h[u][y];
        for(int y=sm-mxv;y>=0;y--){
            tmp[y]=(inv(f[v][mxv])*val[y+mxv])%mod;
            for(int x=1;x<=mxv;x++){
                val[x+y]+=mod*mod-tmp[y]*f[v][x];
                val[x+y]%=mod;
            }
        }
        
        for(int x=1;x<=mxv;x++){
            for(int y=0;y<=sm-mxv;y++){
                int p=f[v][x]*tmp[y]; p%=mod;
                int t=x*iv[x+y]; t%=mod;
                ans+=(p*(mod+1-t))%mod*sz[v]; ans%=mod;
                f[u][x+1]+=p*t; f[u][x+1]%=mod;
            }
        }
    }

    return;
}

void run(){
    ans=0;
    std::cin>>n; for(int i=1;i<=n;i++) g[i].clear();

    fac[0]=1; for(int i=1;i<=n;i++) fac[i]=(fac[i-1]*i)%mod;
    ifac[n]=inv(fac[n]); for(int i=n;i>=1;i--) ifac[i-1]=(ifac[i]*i)%mod;
    for(int i=1;i<=n;i++) iv[i]=(ifac[i]*fac[i-1])%mod;

    memset(f,0,sizeof(f));
    memset(h,0,sizeof(h));
    if(n==1) return (void)(std::cout<<0<<'\n');
    for(int i=1;i<n;i++){ int u,v; std::cin>>u>>v;
        g[u].push_back(v),g[v].push_back(u);
    }
    dfs(1,0); solve(1,0);
    std::cout<<ans<<'\n';
    return;
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    std::ios::sync_with_stdio(false);
    std::cin.tie(0),std::cout.tie(0);

    int ID; std::cin>>ID;

    std::cin>>T; while(T--) run();

    return 0;
}