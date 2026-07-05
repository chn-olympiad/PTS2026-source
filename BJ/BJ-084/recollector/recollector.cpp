#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=5e3+10;
const ll mod=998244353;
int c,t;
int n;
ll p[MAXN][MAXN],ans,dp[MAXN],tmp[MAXN];
ll up[MAXN],dw[MAXN];
int sz[MAXN],d[MAXN];
bool vis[MAXN];
vector<int> adj[MAXN];
ll qpow(ll x,ll ind){
    if(ind==0) return 1;
    ll c=qpow(x,ind>>1);
    c=c*c%mod;
    if(ind&1) c=c*x%mod;
    return c;
}
void dfs(int u){
    vis[u]=1;sz[u]=1;d[u]=1;
    int sum=0;
    int s=0;
    for(int v:adj[u]){
        if(vis[v]) continue;
        dfs(v);
        sz[u]+=sz[v];
        d[u]=max(d[v]+1,d[u]);
        s++;
    }
    if(!s){
        p[u][1]=1;
        vis[u]=0;
        return;
    }
    memset(dp,0,sizeof(dp));
    dp[0]=1;
    for(int v:adj[u]){
        if(vis[v]) continue;
        for(int i=0;i<=sum+d[v];i++) tmp[i]=0;
        for(int i=sum;i>=0;i--){
            for(int j=d[v];j>=1;j--){
                tmp[i+j]+=dp[i]*p[v][j]%mod;
            }
        }
        sum+=d[v];
        for(int i=0;i<=sum;i++) dp[i]=tmp[i]%mod;
    }
    for(int v:adj[u]){
        if(vis[v]) continue;
        sum-=d[v];
        for(int i=0;i<=sum;i++) tmp[i]=0;
        ll ddv=qpow(p[v][d[v]],mod-2);
        for(int i=sum;i>=0;i--){
            if(!p[v][d[v]]) continue;
            tmp[i]=dp[i+d[v]]*ddv%mod;
            for(int j=d[v];j>=1;j--){
                dp[i+j]-=tmp[i]*p[v][j]%mod;
                dp[i+j]%=mod;
            }
        }
        for(int i=0;i<=sum;i++) dp[i]=tmp[i];
        for(int i=1;i<=d[v];i++){
            ll f=0;
            for(int j=0;j<=sum;j++){
                f+=(up[i+j-1]*dw[i+j]%mod)*dp[j]%mod;
            }
            f%=mod;
            p[u][i+1]+=(i*p[v][i]%mod)*f%mod;
            ans+=i*((p[v][i]*f%mod)*(sz[u]-sz[v]-1)%mod)%mod;
        }
        ans%=mod;
        for(int i=0;i<=sum+d[v];i++) tmp[i]=0;
        for(int i=sum;i>=0;i--){
            for(int j=d[v];j>=1;j--){
                tmp[i+j]+=dp[i]*p[v][j]%mod;
            }
        }
        sum+=d[v];
        for(int i=0;i<=sum;i++) dp[i]=tmp[i]%mod;
    }
    for(int i=1;i<=d[u];i++){
        p[u][i]%=mod;
    }
    while(p[u][d[u]]==0) d[u]--;
    vis[u]=0;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    up[0]=1;
    for(int i=1;i<=5000;i++) up[i]=up[i-1]*i%mod;
    dw[5000]=qpow(up[5000],mod-2);
    for(int i=5000;i>=1;i--) dw[i-1]=dw[i]*i%mod;
    cin>>c>>t;
    while(t--){
        memset(p,0,sizeof(p));
        cin>>n;ans=0;
        for(int i=1;i<=n;i++) adj[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        dfs(1);
        ans=(ans+mod)%mod;
        cout<<ans<<'\n';
    }
    return 0;
}
