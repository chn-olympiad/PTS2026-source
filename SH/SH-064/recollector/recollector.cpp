#include<bits/stdc++.h>
#define pb push_back
using namespace std;
constexpr int N=5009,mod=998244353;
typedef long long ll;
int n,sz[N],ans[N];
vector<int> to[N],son[N];
void dfs_pre(int u,int fa){
    sz[u]=1;
    son[u].pb(-1);
    for(int v:to[u]){
        if(v==fa) continue;
        son[u].pb(v);
        dfs_pre(v,u);
        sz[u]+=sz[v];
    }
}
int qpow(int x,int y){
    int ans=1;
    while(y){
        if(y&1) ans=1ll*ans*x%mod;
        x=1ll*x*x%mod;
        y>>=1;
    }
    return ans;
}
int dp[N][N],mx[N],psum[N],ssum[N],lst[N];
vector<int> pre[N],suf[N];
void dfs_dp(int u){
    if(son[u].size()==1){
        dp[u][1]=1;
        lst[u]=1;
        mx[u]=1;
        return;
    }
    for(int v:son[u]){
        if(v!=-1){
            dfs_dp(v);
            mx[u]=max(mx[u],mx[v]+1);
        }
    }
    // shuffle(son[u].begin(),son[u].end());
    // sort(son[u].begin(),son[u].end(),[&](int x,int y){
    //     if(x==-1) return true;
    //     else if(y==-1) return false;
    //     else return mx[x]<mx[y];
    // });
    int cnt=son[u].size()-1;
    pre[0].resize(1);
    pre[0][0]=1; psum[0]=0;
    for(int i=1;i<=cnt;i++){
        psum[i]=psum[i-1]+mx[son[u][i]];
        pre[i].resize(psum[i]+1);
        for(int k=lst[son[u][i]];k<=mx[son[u][i]];k++){
            if(!dp[son[u][i]][k]) continue;
            for(int j=min(psum[i],psum[i-1]+k);j>=k;j--){
                pre[i][j]=(pre[i][j]+1ll*pre[i-1][j-k]*dp[son[u][i]][k]%mod)%mod;
            }
        }
    }
    suf[cnt+1].resize(1);
    suf[cnt+1][0]=1; ssum[cnt+1]=0;
    for(int i=cnt;i>=1;i--){
        ssum[i]=ssum[i+1]+mx[son[u][i]];
        suf[i].resize(ssum[i]+1);
        for(int k=lst[son[u][i]];k<=mx[son[u][i]];k++){
            if(!dp[son[u][i]][k]) continue;
            for(int j=min(ssum[i],ssum[i+1]+k);j>=k;j--){
                suf[i][j]=(suf[i][j]+1ll*suf[i+1][j-k]*dp[son[u][i]][k]%mod)%mod;
            }
        }
    }
    for(int i=1;i<=cnt;i++){
        int v=son[u][i];
        vector<int> prob(psum[i-1]+ssum[i+1]+1,0);
        int st=1e9;
        for(int j=0;j<=psum[i-1];j++){
            if(!pre[i-1][j]) continue;
            for(int k=0;k<=ssum[i+1];k++){
                prob[j+k]=(prob[j+k]+1ll*pre[i-1][j]*suf[i+1][k]%mod)%mod;
                if(prob[j+k]) st=min(st,j+k);
            }
        }
        for(int l=st;l<=psum[i-1]+ssum[i+1];l++){
            if(!prob[l]) continue;
            for(int j=lst[v];j<=mx[v];j++){
                dp[u][j+1]=(dp[u][j+1]+1ll*prob[l]*j%mod*qpow(l+j,mod-2)%mod*dp[v][j]%mod)%mod;
                if(dp[u][j+1]) lst[u]=min(lst[u],j+1);
                (ans[v]+=1ll*prob[l]*j%mod*qpow(l+j,mod-2)%mod*dp[v][j]%mod)%=mod;
            }
        }
    }
    for(int i=0;i<=cnt+1;i++){
        pre[i].clear();
        pre[i].shrink_to_fit();
        psum[i]=0;
    }
    for(int i=cnt+1;i>=0;i--){
        suf[i].clear();
        suf[i].shrink_to_fit();
        ssum[i]=0;
    }
    // cerr<<"_ok\n";
}
void solve(){
    // memset(dp,0,sizeof(dp));
    cin>>n;
    for(int i=1;i<=n;i++) to[i].clear(),son[i].clear(),ans[i]=0,sz[i]=0,mx[i]=0,lst[i]=n;
    for(int i=2;i<=n;i++){
        int u,v;
        cin>>u>>v;
        to[u].pb(v);
        to[v].pb(u);
    }
    dfs_pre(1,0);
    dfs_dp(1);
    int ret=0;
    for(int i=2;i<=n;i++){
        ret=(ret+1ll*sz[i]*(mod+1-ans[i])%mod)%mod;
        // cout<<mod+1-ans[i]<<" "<<sz[i]<<"\n";
    }
    // cout<<"\n\n\n\n";
    cout<<ret<<"\n";
    for(int i=1;i<=n;i++){
        for(int j=0;j<=mx[i];j++) dp[i][j]=0;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}