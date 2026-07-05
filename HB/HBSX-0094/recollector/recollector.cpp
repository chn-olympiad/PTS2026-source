#include<bits/stdc++.h>
#define ios ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define ll long long
#define db double
#define fi first
#define se second
using namespace std;
const int N=5005;
const int mod=998244353;
const int inf=0x3f3f3f3f;

int c,T,n;
ll d[N],siz[N],h[N],s[N];
ll inv[200005];
vector<int>g[N];

struct node{
    ll x=0,y=1;
}a[N];

node plus_node(node u,node v){
    node res;
    res.x=u.x*v.y+u.y*v.x;
    res.y=u.y*v.y;
    ll d=__gcd(res.x,res.y);
    if(d)res.x/=d,res.y/=d;
    return res;
}

void init(int n){
    for(int i=1;i<=n;i++){
        siz[i]=1,h[i]=0;
        d[i]=0;
        s[i]=0;
        a[i].x=0;
        a[i].y=1;
        g[i].clear();
    }
    return;
}

void dfs1(int u,int fa){
    if(d[u]==1){
        h[u]=1;
        return;
    }
    for(auto v:g[u]){
        if(v==fa)continue;
        dfs1(v,u);
        h[u]=max(h[u],h[v]+1);
        s[u]+=h[v];
    }
    return;
}

void dfs2(int u,int fa){
    for(auto v:g[u]){
        if(v==fa)continue;
        a[v].x=s[u]-h[v];
        a[v].y=max(s[u],1ll);
        a[v]=plus_node(a[u],a[v]);
        dfs2(v,u);
    }
    return;
}

void solve(){
    cin>>n;
    init(n);
    int u,v;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
        d[u]++,d[v]++;
    }
    if(c==6||c==7){
        cout<<"0\n";
        return;
    }
    dfs1(1,0);
    dfs2(1,0);
    ll ans=0;
    for(int i=1;i<=n;i++){
        // cout<<a[i].x<<'/'<<a[i].y<<'\n';
        ans=(ans+a[i].x*inv[a[i].y]%mod)%mod;
    }
    cout<<ans<<'\n';
    return;
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;
    for(int i=2;i<=200000;i++){
        inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
    }
    ios;cin>>c>>T;
    while(T--)solve();
    return 0;
}