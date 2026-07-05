#include<bits/stdc++.h>
#define re return
#define int long long
#define rep(i,n) for(int i=0;i<n;i++)
#define forn(i,a,n) for(int i=a;i<n;i++)
#define sz(s) (int)(s.size())
#define pb push_back
#define ford(i,n) for(int i=n-1;i>=0;i--)
#define all(s) s.begin(),s.end()
#define vi vector<int>
#define mod 998244353
using namespace std;
int n;
vi v[5010];
int C,TT;
int dp[5010][5010],mxdep[5010],siz[5010];
int f[5010],g[5010],p[5010];
int iv[5010];
int q_p(int x,int y){
    int res=1;
    while(y){
        if(y&1)res=res*x%mod;
        y>>=1;
        x=x*x%mod;
    }
    re res;
}
int T=0;
void dfs(int x,int fx){
    mxdep[x]=siz[x]=1;
    for(int u:v[x]){
        if(u==fx)continue;
        dfs(u,x);
        siz[x]+=mxdep[u];
        mxdep[x]=max(mxdep[x],mxdep[u]+1);
    }
    forn(i,1,mxdep[x]+1)dp[x][i]=0;
    rep(i,siz[x]+1)f[i]=0;
    siz[x]=0;
    f[0]=1;
    // T-=clock();
    for(int u:v[x]){
        if(u==fx)continue;
        for(int i=siz[x]+mxdep[u];i>=1;i--){
            f[i]=0;
            for(int j=max(1ll,i-siz[x]);j<=min(i,mxdep[u]);j++){
                f[i]+=f[i-j]*dp[u][j]%mod;
            }
            f[i]%=mod;
        }
        f[0]=0;
        siz[x]+=mxdep[u];
        // if(x==1){
        //     forn(i,0,siz[x]+1)cout<<f[i]<<" ";
        //     cout<<"\n";
        // }
    }
    // T+=clock();
    for(int u:v[x]){
        if(u==fx)continue;
        int mnl=1;
        while(mnl<=mxdep[u]&&dp[u][mnl]==0)mnl++;
        int inv=q_p(dp[u][mnl],mod-2);
        rep(i,siz[x]+1-mxdep[u]){
            g[i]=f[i+mnl];
            for(int j=mnl+1;j<=min(i+mnl,mxdep[u]);j++){
                g[i]-=g[i+mnl-j]*dp[u][j]%mod;
            }
            g[i]%=mod;
            g[i]=g[i]*inv%mod;
            if(g[i]<0)g[i]+=mod;
        }
        // if(x==12){
        //     // cout<<mnl<<" ";
        //     rep(i,siz[x]+1-mnl){
        //         cout<<g[i]<<" ";
        //     }
        //     cout<<"\n";
        // }
        rep(i,siz[x]+1-mxdep[u])
        for(int j=mnl;j<=mxdep[u];j++){
            dp[x][j+1]+=g[i]*dp[u][j]%mod*j%mod*iv[i+j]%mod;
            p[u]+=g[i]*dp[u][j]%mod*i%mod*iv[i+j]%mod;
            p[u]%=mod;
        }
    }
    forn(i,1,mxdep[x]+1)dp[x][i]%=mod;
    if(sz(v[x])==1&&x)
    dp[x][1]=1;
    // cout<<x<<"\n";
    // forn(i,0,mxdep[x]+1)
    // cout<<dp[x][i]<<" ";
    // cout<<"\n";
}
void dfs2(int x,int fx){
    for(int u:v[x]){
        if(u==fx)continue;
        p[u]+=p[x];
        p[u]%=mod;
        dfs2(u,x);
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>TT;
    rep(i,5010)iv[i]=q_p(i,mod-2);
    while(TT--){
        cin>>n;
        rep(i,n)v[i].clear();
        rep(i,n-1){
            int a,b;
            cin>>a>>b;
            a--,b--;
            v[a].pb(b);
            v[b].pb(a);
        }
        rep(i,n)p[i]=0;
        dfs(0,-1);
        dfs2(0,-1);
        int sum=0;
        rep(i,n)sum+=p[i];sum%=mod;
        cout<<sum<<"\n";
    }
    // cerr<<1.00*T/CLOCKS_PER_SEC<<"\n";
    re 0;
}