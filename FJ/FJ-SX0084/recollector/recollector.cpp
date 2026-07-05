#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
ll n,md=998244353;
int c,T,t=0,h[100005];
struct node{
    int to,nx;
}p[100005];
ll inv[20005];
ll power(ll x,ll up){
    ll res=1;
    while(up){
        if(up&1)res=(res*x)%md;
        x=(x*x)%md;
        up/=2;
    }
    return res;
}
void pre(){
    inv[1]=1;
    for(int i=2;i<=20000;i++)inv[i]=power(i,md-2);
}
void add(int u,int v){
    p[++t].to=v;
    p[t].nx=h[u];
    h[u]=t;
}
ll mxs[20005],dp[20005],hv[5005];//heavy'wish'//wo shi ju ruo
ll d[5005],son[5005],f[5005];
struct frac{
    int top,root;
}q[5005];
void dfs(int u,int fa){
    mxs[u]=1;ll res=1;
    f[u]=fa;
    d[u]=d[fa]+1;son[u]=1;
    for(int i=h[u];i;i=p[i].nx){
        int v=p[i].to;
        dfs(v,u);
        son[u]+=son[v];
    }
}
ll invr(ll x){
    return power(x,md-2);
}
void dpdfs(int u){
    ll rt=0;
    dp[u]=1;
    if(!h[u]){
        return ;
    }
    for(int i=h[u];i;i=p[i].nx){
        dpdfs(p[i].to);
        int v=p[i].to;
        rt+=dp[v];
    }
    ll op=invr(rt);
    for(int i=h[u];i;i=p[i].nx){
        int v=p[i].to;
        dp[u]=(dp[u]+(dp[v]*(dp[v]*op)%md)%md)%md;
        hv[v]=(1-(dp[v]*op)%md+md)%md;
        //cout<<v<<' '<<hv[v]<<"\n";
    }
    //cout<<u<<" hv: "<<dp[u]<<"\n";
}
void check(int u){
    if(d[u]>2)hv[u]=(hv[u]*hv[f[u]])%md;
    //cout<<u<<" new: "<<hv[u]<<"\n";
    for(int i=h[u];i;i=p[i].nx){
        check(p[i].to);
    }
}
void work(){
    cin>>n;
    t=0;
    for(int i=1;i<=n;i++)h[i]=0;
    bool chain=1;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        if(u>v)swap(u,v);
        add(u,v);
        if(v!=u+1)chain=0;
    }
    if(chain){cout<<0<<"\n";return;}
    d[0]=0;
    dfs(1,0);
    dpdfs(1);
    //check(1);
    ll ans=0;
    for(int i=2;i<=n;i++){
        //cout<<i<<" "<<son[i]<<' '<<hv[i]<<"\n";
        ans=(ans+(son[i]*hv[i])%md)%md;
    }
    cout<<ans<<"\n";
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    pre();
    cin>>c>>T;
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    while(T--)
        work();
    return 0;
}
