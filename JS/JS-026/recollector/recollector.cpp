#include<bits/stdc++.h>
using namespace std;
#define fr first
#define sc second
#define lowbit(x) (x&(-x))
#define pb push_back
typedef long long ll;
vector<int> g[5005];
const int mod=998244353;
int w[5005];
void dfs1(int x,int p){
    vector<int> nw;
    for(int i=0;i<g[x].size();i++){
        int u=g[x][i];
        if(u==p) continue;
        nw.pb(u);
    }
    g[x]=nw;
    for(int i=0;i<g[x].size();i++){
        int u=g[x][i];
        dfs1(u,x);
        w[x]=max(w[x],w[u]+1);
    }
}
ll dp[5005][5005],F[5005],nF[5005],P[5005],prob[5005],inv[5005];
ll tmp[5005];
ll qp(ll a,ll x){
    ll ans=1;
    while(x){
        if(x%2) ans=(ans*a)%mod;
        a=(a*a)%mod;
        x/=2;
    }
    return ans;
}
void dfs2(int x){
    int m=g[x].size(),sum=0;
    if(!m){
        dp[x][1]=1;
        return;
    }
    for(int i=0;i<m;i++){
        int u=g[x][i];
        dfs2(u);
        sum+=w[u];
    }
    for(int j=0;j<sum+2;j++) F[j]=nF[j]=0;
    F[0]=1;
    sum=0;
    for(int i=0;i<m;i++){
        int u=g[x][i];
        for(int j=i;j<=sum;j++) for(int k=1;k<=w[u];k++) nF[j+k]=(nF[j+k]+F[j]*dp[u][k])%mod;
        sum+=w[u];
        for(int j=i+1;j<=sum;j++){
            F[j]=nF[j];
            nF[j]=0;
        }
    }
    for(int i=0;i<m;i++){
        int u=g[x][i];
        for(int j=m;j<=sum;j++) tmp[j]=F[j];
        for(int j=0;j<=sum-w[u];j++) P[j]=0;
        ll val=qp(dp[u][w[u]],mod-2);
        for(int s=sum-w[u];s>=m-1;s--){
            P[s]=(tmp[s+w[u]]*val)%mod;
            for(int L=1;L<=w[u];L++){
                tmp[L+s]=(tmp[L+s]-P[s]*dp[u][L])%mod;
                if(tmp[L+s]<0) tmp[L+s]+=mod;
            }
        }
        for(int L=1;L<=w[u];L++) for(int s=m-1;s<=sum-w[u];s++){
            ll tmp=L*dp[u][L]%mod*P[s]%mod*inv[L+s]%mod;
            prob[u]=(prob[u]+tmp)%mod;
            dp[x][L+1]=(dp[x][L+1]+tmp)%mod;
        }
    }
}
ll f[5005];
void dfs3(int x){
    for(int i=0;i<g[x].size();i++){
        int u=g[x][i];
        f[u]=(f[x]+mod+1-prob[u])%mod;
        dfs3(u);
    }
}
void solve(){
    int n;cin>>n;
    for(int i=0;i<n+2;i++){
        g[i].clear();
        w[i]=1;
        prob[i]=0;
        f[i]=0;
        for(int j=0;j<n+2;j++) dp[i][j]=0;
    }
    for(int i=0;i<n-1;i++){
        int u,v;cin>>u>>v;u--;v--;
        g[u].pb(v);g[v].pb(u);
    }
    dfs1(0,-1);
    dfs2(0);
    dfs3(0);
    ll ans=0;
    for(int i=0;i<n;i++) ans+=f[i];
    //for(int i=0;i<n;i++) cout<<prob[i]<<" ";cout<<endl;
    //for(int i=0;i<n;i++){
    //    cout<<i+1<<": ";
    //    for(int j=1;j<=w[i];j++) cout<<dp[i][j]<<" ";cout<<endl;
    //}
    cout<<ans%mod<<'\n';
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=0;i<=5000;i++) inv[i]=qp(i,mod-2);
    int c,t;cin>>c>>t;
    while(t--) solve();
    return 0;
}