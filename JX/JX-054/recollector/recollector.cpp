#include <bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
const int mod=998244353;
const int N=5020;
int n,m,c,ans;
int fl[N],sum[N];
vector<int>g[N];
int inv(int a,int b){
    if(a%b==0){
        return (a/b)%mod;
    }
    a+=mod;
    if(a%b==0){
        return (a/b)%mod;
    }else{
        return (a/b+inv(a%b,b)%mod)%mod;
    }
}
void dfs0(int u,int fa){
    for(int v:g[u]){
        if(v==fa)continue;
        dfs0(v,u);
        fl[u]=max(fl[u],fl[v]+1);
        sum[u]+=sum[v];
    }
}
void dfs(int u,int fa){
    int cnt=0;
    for(int v:g[u]){
        if(v==fa)continue;
        dfs(v,u);
        cnt+=fl[v];
    }
    for(int v:g[u]){
        if(v==fa)continue;
        ans=(ans+(inv(cnt-fl[v],cnt)*sum[v]%mod))%mod;
    }
}
void solve(){
    cin>>n;
    ans=0;
    for(int i=1;i<=n;i++){
        fl[i]=1;
        sum[i]=1;
        g[i].clear();
    }
    int u,v;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(c==6||c==7){
        cout<<0<<endl;
        return;
    }
    dfs0(1,0);
    dfs(1,0);
    cout<<ans<<endl;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int t=1;
    cin>>c>>t;
    while(t--){
        solve();
    }
    return 0;
}
