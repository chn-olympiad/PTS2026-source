#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define mkp make_pair
#define mxn 5003
#define md 998244353
#define umap unordered_map
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define rept(i,a,b) for(int i=(a);i<(b);++i)
#define drep(i,a,b) for(int i=(a);i>=(b);--i)
#define pq priority_queue
using namespace std;
inline int read(){
    int x=0;bool fl=0;char c=getchar();
    while(!isdigit(c)){if(c=='-')fl=1;c=getchar();}
    while(isdigit(c))x=(x<<3)+(x<<1)+(c^48),c=getchar();
    return fl?-x:x;
}
inline ll power(ll x,ll y){
    ll s=1;
    for(;y;y>>=1){
        if(y&1)s=s*x%md;
        x=x*x%md;
    }
    return s;
}
int tp,T,n,sz[mxn];
ll ans,f[mxn][mxn],dp[mxn],f1[mxn],d1[mxn],inv[mxn];
vector<int>g[mxn];
void dfs(int x,int fa){
    sz[x]=1;
    if(g[x].empty()||(g[x].size()==1&&g[x][0]==fa)){
        f[x][1]=1;
        return;
    }
    for(int i:g[x])if(i!=fa){
        dfs(i,x);
        sz[x]+=sz[i];
        ans=(ans+sz[i])%md;
    }
    rep(i,0,sz[x])dp[i]=f[x][i]=0;
    dp[0]=1,sz[x]=1;
    for(int i:g[x])if(i!=fa){
        rep(j,0,sz[x])d1[j]=dp[j],dp[j]=0;
        drep(j,sz[x],0)if(d1[j]){
            rep(k,1,sz[i])if(f[i][k]){
                dp[j+k]=(dp[j+k]+d1[j]*f[i][k])%md;
            }
        }
        sz[x]+=sz[i];
    }
    // rep(j,0,sz[x])cout<<x<<' '<<j<<":"<<dp[j]<<'\n';
    for(int i:g[x])if(i!=fa){
        rep(j,0,sz[x])f1[j]=dp[j],d1[j]=0;
        int r=sz[i];
        while(!f[i][r])r--;
        ll xi=power(f[i][r],md-2);
        drep(j,sz[x],r)if(f1[j]){
            ll v=f1[j]*xi%md;
            d1[j-r]=v;
            rep(k,1,r)if(f[i][k])f1[j-r+k]=(f1[j-r+k]-v*f[i][k])%md;
        }
        // rep(j,0,sz[x]-sz[i])cout<<x<<' '<<i<<' '<<j<<":"<<d1[j]<<'\n';
        rep(j,0,sz[x]-sz[i])if(d1[j]){
            rep(k,1,r)if(f[i][k]){
                ans=(ans-d1[j]*f[i][k]%md*inv[j+k]%md*k%md*sz[i])%md;
                // cout<<x<<' '<<i<<' '<<k<<"::"<<d1[j]<<' '<<f[i][k]<<'\n';
                f[x][k+1]=(f[x][k+1]+d1[j]*f[i][k]%md*inv[j+k]%md*k)%md;
            }
        }
    }
    // rep(i,0,sz[x])dp[i]=0;
    // dp[0]=1,sz[x]=1;
    // for(int i:g[x])if(i!=fa){
    //     rep(j,0,sz[x])d1[j]=dp[j],dp[j]=0;
    //     drep(j,sz[x],0)if(d1[j]){
    //         rep(k,1,sz[i])if(f[i][k]){
    //             dp[j+k]=(dp[j+k]+d1[j]*f[i][k]%md*k%md*sz[i])%md;
    //         }
    //     }
    //     sz[x]+=sz[i];
    // }
    // rep(i,0,sz[x])if(dp[i])ans=(ans-dp[i]*inv[i])%md;
    // rep(j,0,sz[x])cout<<x<<' '<<j<<":"<<f[x][j]<<'\n';
}
void solve(){
    n=read();
    rep(i,1,n)g[i].clear();
    for(int i=1,x,y;i<n;++i){
        x=read(),y=read();
        g[x].pb(y),g[y].pb(x);
    }
    ans=0;
    dfs(1,0);
    cout<<(ans+md)%md<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    tp=read(),T=read();
    inv[1]=1;
    rep(i,2,5000)inv[i]=inv[md%i]*(md-md/i)%md;
    while(T--)solve();
    return 0;
}