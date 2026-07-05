#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N = 5e3+10;
const ll p = 998244353;
int c,t,n;
ll ans,siz[N];
vector<int> e[N];
ll ksm(ll base,ll b){
    ll res=1ll;
    while(b){
        if(b&1) res=res*base%p;
        base=base*base%p;
        b>>=1;
    }
    return res;
}
ll ny(ll x){return ksm(x,p-2);}
ll dp[N][N],f[N],b[N];
void dfs(int u,int x,ll pos,ll len){
    if(x==e[u].size()){

        for(int i=0;i<x;i++){
            if(e[u][i]==f[u]) continue;
            ll posb=b[i]*ny(len)%p;
            (dp[u][b[i]+1]+=pos*posb%p)%=p;
            (ans+=pos*(p+1-posb)%p*siz[e[u][i]]%p)%=p;
        }
        return ;
    }
    int v=e[u][x];
    if(v==f[u]) dfs(u,x+1,pos,len);
    for(int i=1;i<=n;i++){
        if(dp[v][i]==0) continue;
        b[x]=i;
        dfs(u,x+1,pos*dp[v][i]%p,len+i);
    }
}
void dfs(int u,int pre){
    siz[u]=1;f[u]=pre;
    for(int v:e[u]){
        if(v==pre) continue;
        dfs(v,u);
        siz[u]+=siz[v];
    }
    if(e[u].size()==1 && e[u][0]==pre) dp[u][1]=1;
    else dfs(u,0,1,0);
   // cout<<u<<" : "<< dp[u][1]<<"\n";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n;memset(dp,0,sizeof dp);ans=0;
        for(int i=1;i<=n;i++) e[i].clear(),f[i]=0;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
        cout<<ans<<"\n";
    }
    return 0;
}
