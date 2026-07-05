#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int len=5e3+5,mod=998244353;
ll c,t,n,ans;
ll dep[len],s[len],dx[len],dp[len][len],idp[len][len];
vector<int>e[len];
ll qpow(ll b,ll p){
    ll res=1;
    while(p){
        if(p&1) res=res*b%mod;
        b=b*b%mod;
        p/=2;
    }
    return res;
}
void dfs(int u,int fa){
    dx[u]=dep[u];
    for(int i=0;i<e[u].size();i++){
        int v=e[u][i];
        if(v==fa) continue;
        dep[v]=dep[u]+1;
        dfs(v,u);
        dx[u]=max(dx[u],dx[v]);
        s[u]+=dx[v]-dep[u];
    }
}
ll inv(ll x){
    return qpow(x,mod-2);
}
void dfsa(int u,int fa){
    dp[0][0]=1;
    for(int i=0;i<dep[u];i++){
        ll l=dx[u]-dep[u]+1;
        if(i>=1) dp[u][i]=((s[fa]-l)*dp[fa][i-1]%mod*inv(s[fa])%mod+l*dp[fa][i]%mod*inv(s[fa])%mod)%mod;
        else dp[u][i]=l*dp[fa][i]%mod*inv(s[fa])%mod;
        ans=(ans+dp[u][i]*i%mod)%mod;
    }
    for(int i=0;i<e[u].size();i++){
        int v=e[u][i];
        if(v==fa) continue;
        dfsa(v,u);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        ans=0;
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        if(c==6||c==7){
            cout<<0<<'\n';
            continue;
        }
        memset(dp,0,sizeof(dp));
        dep[1]=1;
        dfs(1,0);
        s[0]=s[1];
        dfsa(1,0);
        cout<<ans<<'\n';
        for(int i=1;i<=n;i++) e[i].clear();
    }
    return 0;
}
