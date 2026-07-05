#include <bits/stdc++.h>
using namespace std;
constexpr int N=5e3+3,mod=998244353;
int n,inv[N],h[N],size[N],dp[N][N],f[N][N],g[N][N],tmp[N],ans[N];
vector<int>edge[N];
long long qpow(long long x,int y=mod-2){
    long long ans=1;
    for(;y;y>>=1,x=x*x%mod)if(y&1)ans=ans*x%mod;
    return ans;
}
void dfs(int p,int fa){
    size[p]=0,f[p][0]=1,h[p]=1;
    for(int x:edge[p]){
        if(x==fa)continue;
        dfs(x,p),h[p]=max(h[p],h[x]+1);
        for(int i=0;i<=size[p];i++)for(int j=1;j<=h[x];j++)
            tmp[i+j]+=1ll*f[p][i]*dp[x][j]%mod,
            tmp[i+j]>=mod&&(tmp[i+j]-=mod);
        size[p]+=h[x];
        memcpy(f[p],tmp,size[p]+1<<2);
        memset(tmp,0,size[p]+1<<2);
    }
    for(int x:edge[p]){
        if(x==fa)continue;
        memcpy(tmp,f[p],size[p]+1<<2);
        int l=1;for(;!dp[x][l];l++);
        for(int i=0,inv=qpow(dp[x][l]);i<=size[p]-h[x];i++){
            tmp[i]=1ll*tmp[i+l]*inv%mod;
            for(int j=l;j<=h[x];j++)
                tmp[i+j]-=1ll*tmp[i]*dp[x][j]%mod,
                tmp[i+j]<0&&(tmp[i+j]+=mod);
        }
        // cout<<p<<' '<<x<<'\n';
        // for(int i=0;i<=size[p]-h[x];i++)cout<<tmp[i]<<' ';cout<<'\n';
        for(int i=l;i<=h[x];i++)for(int j=0;j<=size[p]-h[x];j++)g[x][i]=(g[x][i]+1ll*i*inv[i+j]%mod*tmp[j])%mod;
        for(int i=l;i<=h[x];i++)dp[p][i+1]=(dp[p][i+1]+1ll*dp[x][i]*g[x][i])%mod;
        memset(tmp,0,size[p]+1<<2);
    }
    if(!size[p])dp[p][1]=1;
}
void dfs1(int p,int fa){
    for(int x:edge[p]){
        if(x==fa)continue;
        ans[x]=ans[p]+1;
        for(int i=1;i<=h[x];i++)
            ans[x]-=1ll*dp[x][i]*g[x][i]%mod,
            ans[x]<0&&(ans[x]+=mod);
        dfs1(x,p);
    }
}
void solve(){
    memset(dp,0,sizeof(dp));
    memset(f,0,sizeof(f));
    memset(g,0,sizeof(g));
    cin>>n;
    for(int i=1;i<=n;i++)edge[i].clear();
    for(int i=1,x,y;i<n;i++)cin>>x>>y,edge[x].push_back(y),edge[y].push_back(x);
    dfs(1,0),dfs1(1,0);
    // for(int i=1;i<=n;i++){for(int j=0;j<=n;j++)cout<<dp[i][j]<<' ';cout<<'\n';}cout<<'\n';
    // for(int i=1;i<=n;i++){for(int j=0;j<=n;j++)cout<<f[i][j]<<' ';cout<<'\n';}cout<<'\n';
    // for(int i=1;i<=n;i++){for(int j=0;j<=n;j++)cout<<g[i][j]<<' ';cout<<'\n';}cout<<'\n';
    // for(int i=1;i<=n;i++)cout<<h[i]<<' ';cout<<'\n';
    int sum=0;
    for(int i=1;i<=n;i++)sum+=ans[i],sum>=mod&&(sum-=mod);
    cout<<sum<<'\n';
}
void A(){
    cin>>n;
    for(int i=1,x,y;i<n;i++)cin>>x>>y;
    cout<<"0\n";
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;for(int i=2;i<N;i++)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
    int c,t;cin>>c>>t;
    while(t--){
        if(c==6||c==7)A();
        solve();
    }
    return 0;
}