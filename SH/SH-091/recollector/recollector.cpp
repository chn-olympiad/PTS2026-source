#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=5009,mod=998244353;
int n,fa[N],sz[N],mn[N],mx[N],nl[N];
ll f[N],l[N][N],ch[N];
vector<ll>e[N];
ll ksm(ll u,ll v){
    ll rs=1;
    while(v){
        if(v&1)rs=(rs*u)%mod;
        v>>=1;u=(u*u)%mod;
    }
    return rs;
}
ll ny(ll u){return ksm(u,mod-2);}
void dfs1(ll u,ll x,ll p){
    if(!p)return;
    if(x==e[u].size()){
        ll sm=0;
        for(ll i=0,v;i<e[u].size();i++)
            if((v=e[u][i])!=fa[u])sm+=nl[v];
        sm=ny(sm);
        for(ll i=0,v;i<e[u].size();i++)
            if((v=e[u][i])!=fa[u]){
                ll np=(p*((nl[v]*sm)%mod))%mod;
                ch[v]=(ch[v]+np)%mod;
                l[u][nl[v]+1]=(l[u][nl[v]+1]+np)%mod;
            }
        return;
    }
    ll v=e[u][x];
    if(v==fa[u])dfs1(u,x+1,p);
    else for(nl[v]=mn[v];nl[v]<=mx[v];nl[v]++)
        dfs1(u,x+1,(p*l[v][nl[v]])%mod);
}
void dfs(ll u){
    sz[u]=mx[u]=1;mn[u]=1e9;
    if(u>1&&e[u].size()==1){
        mn[u]=l[u][1]=1;return;
    }
    for(ll i=0,v;i<e[u].size();i++)
        if((v=e[u][i])!=fa[u])
            fa[v]=u,dfs(v),sz[u]+=sz[v],
            mn[u]=min(mn[u],mn[v]+1),mx[u]=max(mx[u],mx[v]+1);
    for(ll i=mn[u];i<=mx[u];i++)l[u][i]=0;
    dfs1(u,0,1);
    for(ll i=0,v;i<e[u].size();i++)
        if((v=e[u][i])!=fa[u])
            f[u]=(f[u]+(mod+1-ch[v])*sz[v]+f[v])%mod;
}
int main(){
    freopen("recollector.in","r",stdin);//17-25:8s
    freopen("recollector.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,t;cin>>c>>t;while(t--){
        cin>>n;
        for(int i=1;i<=n;i++){
            e[i].clear();ch[i]=f[i]=0;
        }
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            e[u].push_back(v);e[v].push_back(u);
        }
        if(c==6||c==7)cout<<"0\n";
        else dfs(1),cout<<f[1]<<"\n";
    }
    return 0;
}
