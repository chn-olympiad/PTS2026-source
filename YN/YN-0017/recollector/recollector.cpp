#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll Mod=998244353,N=5005;
ll c,t,n,mp[N],f[N],a[N];
vector<ll>e[N],k[N];
vector<pair<ll,ll>>G[N];
ll power(ll x,ll y){
ll ans=1;
for(;y;y>>=1LL){
if(y&1){
    ans*=x;
    ans%=Mod;
}
x*=x;
x%=Mod;
}
return ans;
}
vector<ll>stk;
void dfs2(ll x,ll tot,ll sum,ll p){
if(x>=tot){
    for(int i=1;i<x;i++){
        int v=stk[i];
        mp[v]+=(a[i])*power(sum,Mod-2)%Mod*p%Mod;
        mp[v]%=Mod;
    }
    return;
}
int v=stk[x];
for(auto [P,val]:G[v]){
        a[x]=val;
    dfs2(x+1,tot,sum+val,p*P);
}
}
void dfs(int x,int fa){
if(fa!=0)
k[x].push_back(fa);
if(e[x].size()==1){
    G[x].push_back({1LL,1LL});
    return;
}
for(auto v:e[x]){
    if(v==fa)continue;
    dfs(v,x);
}
    stk.clear();
stk.push_back(0LL);
for(auto v:e[x]){
    if(v==fa)continue;
    stk.push_back(v);
}
ll son=stk.size();
dfs2(1,son,0,1);
for(int i=1;i<son;i++){
        ll v=stk[i];

    for(auto [p,val]:G[v]){
        G[x].push_back({p*mp[v],val+1});
    }
}
}
int dfs1(ll x){
    if(f[x])return f[x];
    if(x==1){
        return 0;
    }
    for(auto v:k[x]){
        f[x]=dfs1(v)%Mod+(1-mp[x]+Mod)%Mod;
    }
    return f[x];
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
ios::sync_with_stdio(0);
cin.tie(0),cout.tie(0);
cin>>c>>t;
while(t--){
        ll ans=0;
    cin>>n;
    for(ll i=1;i<=n;i++){
        e[i].clear();
        f[i]=mp[i]=0;
    k[i].clear();
    G[i].clear();
    }
    e[1].push_back(0);
    for(ll i=1;i<n;i++){
        ll x,y;
        cin>>x>>y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    dfs(1,0);
    for(ll i=2;i<=n;i++){
        ans+=dfs1(i)%Mod;
        ans%=Mod;
    }
cout<<ans<<"\n";
}return 0;
}
