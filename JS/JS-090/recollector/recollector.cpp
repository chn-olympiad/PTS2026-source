#include <bits/stdc++.h>

#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define rep_(i,l,r) for(int i=(l);i<(r);i++)
#define per(i,l,r) for(int i=(r);i>=(l);i--)
#define pb(x) push_back(x);
#define sz(s) ((int)s.size())

using namespace std;

void inline solve(int C);

signed main(){

    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    int C=0,T=1;
    
    cin >> C;
    cin >> T;

    while(T--) solve(C);

    return 0;
}

const int N=5010,Mod=998244353;

int n,dp[N][N],f[N],f2[N],siz[N],inv[N],ans,maxl;
vector<int> g[N];

void dfs(int u,int fa){
    int tot=0;
    for(int v:g[u]){
        if(v!=fa){
            dfs(v,u);
            tot+=siz[v];
        }
    }
    for(int v:g[u]){
        if(v==fa) continue;
        siz[u]=0;
        f[0]=1;
        for(int v2:g[u]){
            if(v2==fa || v2==v) continue;
            rep(i,0,min(siz[u]+siz[v2],maxl*sz(g[u]))) f2[i]=0;
            rep(i,0,min(maxl*sz(g[u]),siz[u])){
                rep(j,1,min(siz[v2],maxl)){
                    f2[i+j]+=1ll*f[i]*dp[v2][j]%Mod;
                    f2[i+j]%=Mod;
                }
            }
            siz[u]+=siz[v2];
            rep(i,0,min(siz[u],maxl*sz(g[u]))) f[i]=f2[i];
        }
        rep(i,0,min(siz[u],maxl*sz(g[u]))){
            rep(j,1,min(siz[v],maxl)){
                int val=1ll*j*inv[i+j]%Mod*f[i]%Mod*dp[v][j]%Mod;
                (dp[u][j+1]+=val)%=Mod; 
                ans+=1ll*val*(tot-siz[v])%Mod;
                ans%=Mod;
            }
        }
    }
    siz[u]=tot+1;
    if(sz(g[u])-(fa>0)==0) dp[u][1]=1;
}

void inline solve(int C){
    cin >> n;
    if(C>=11 && C<=12) maxl=101;
    else maxl=n;
    inv[0]=0,inv[1]=1;
    rep(i,2,n) inv[i]=1ll*inv[Mod%i]*(Mod-Mod/i)%Mod;
    rep(i,1,n) g[i].clear();
    rep(i,1,n) rep(j,1,n) dp[i][j]=0;
    ans=0;
    rep(i,1,n-1){
        int u,v;
        cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }
    dfs(1,0);
    cout << ans << endl;
}