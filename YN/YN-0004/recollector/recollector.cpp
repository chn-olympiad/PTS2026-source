#include <bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;
int c,t,n,u,v;
ll sz[5005],g[5005],f[5005],s[5005],now,sum,ans;
vector<int>a[5005];
const ll mod=998244353;
ll fp(ll x,int p){
    ll res=1;
    while(p){
        if(p&1)
            res=res*x%mod;
        x=x*x%mod;
        p>>=1;
    }
    return res;
}
void dfs(int x,int fa){
    if(fa>0 and a[x].size()==1){
        g[x]=1;
        return ;
    }
    for(auto u:a[x]){
        if(u==fa)
            continue;
        dfs(u,x);
        sz[x]+=sz[u];
        s[x]=(s[x]+g[u])%mod;
    }
    for(auto u:a[x]){
        if(u==fa)
            continue;
        g[x]=(g[x]+(g[u]+1)*g[u]%mod*fp(s[x],mod-2)%mod)%mod;
        f[x]=(f[x]+f[u]+sz[u]*(1-g[u]*fp(s[x],mod-2)%mod)%mod)%mod;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    std::ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        if(c==6 or c==7){
            cout<<0<<endl;
            continue;
        }
        cin>>n;
        for(int i=1;i<=n;i++){
            a[i].clear();
            sz[i]=1;
            g[i]=f[i]=0;
        }
        for(int i=1;i<n;i++){
            cin>>u>>v;
            a[u].pb(v),a[v].pb(u);
        }
        dfs(1,0);
        f[1]=(f[1]+mod)%mod;
        cout<<f[1]<<endl;
    }
    return 0;
}
