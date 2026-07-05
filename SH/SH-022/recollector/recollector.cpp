#include<bits/stdc++.h>
#define N 5001
#define MOD 998244353
#define Ns 1501
using namespace std;
typedef long long ll;
ll n,son[N],ans,p[N],sz[N],len[N],f[Ns][Ns],d[N],mxd[N],val[N],f2[Ns][Ns],dgr[N],inv[N];
vector<ll> to[N];
struct Node{
    ll p,v;
};
vector<ll> g[Ns][Ns],g2[Ns][Ns],tmp[Ns],tmp2[Ns];
void dfs_tr(ll u,ll fa){
    p[u]=fa; sz[u]=1; d[u]=d[fa]+1; mxd[u]=1; val[u]=0;
    for(ll i=0;i<to[u].size();i++){
        if(to[u][i]==p[u]) continue;
        dfs_tr(to[u][i],u);
        sz[u]+=sz[to[u][i]];
        mxd[u]=max(mxd[u],mxd[to[u][i]]+1);
        val[u]+=mxd[to[u][i]];
    }
    for(ll j=0;j<=mxd[u];j++){
        for(ll i=0;i<=val[u];i++) g[u][j].push_back(0),g2[u][j].push_back(0);
        for(ll i=tmp[j].size();i<=val[u];i++) tmp[j].push_back(0),tmp2[j].push_back(0);
    }
    // printf("tr %lld %lld %lld\n",u,mxd[u],val[u]);
}
ll qp(ll x,ll p){
    ll res=1;
    while(p){
        if(p%2==1) res=res*x%MOD;
        x=x*x%MOD; p/=2;
    }
    return res;
}
Node dfs_calc(ll u,ll fa){
    Node res=(Node){1,0}; len[u]=1;
    if(u!=1&&son[fa]!=u) res.v+=sz[u];
    ll sum=0;
    for(ll i=0;i<to[u].size();i++){
        if(to[u][i]==p[u]) continue;
        ll v=to[u][i];
        Node now=dfs_calc(v,u);
        res.p=res.p*now.p%MOD;
        res.v=(res.v+now.v)%MOD;
        sum+=len[v];
    }
    if(!son[u]) return res;
    len[u]=len[son[u]]+1;
    res.p=res.p*len[son[u]]%MOD*qp(sum,MOD-2)%MOD;
    return res;
}
void input(){
    scanf("%lld",&n); ll mx=0;
    for(ll i=1;i<=n;i++)
        for(ll j=0;j<=mxd[i];j++){
            g[i][j].clear();
            g2[i][j].clear();
            mx=max(mx,mxd[i]);
        }
    for(ll i=1;i<=n;i++) to[i].clear(),d[i]=mxd[i]=val[i]=dgr[i]=0;
    ans=0;
    for(ll i=1;i<n;i++){
        ll u,v; scanf("%lld %lld",&u,&v);
        to[u].push_back(v);
        to[v].push_back(u);
        dgr[u]++; dgr[v]++;
    }
}
void dfs_dp(ll u,ll fa){
    // printf("dp %lld %lld\n",u,fa);
    for(ll j=1;j<=mxd[u];j++) f[u][j]=f2[u][j]=0;
    g[u][0][0]=1; ll cn=0,sn=0,mx=0;
    for(ll i=0,v;i<to[u].size();i++){
        v=to[u][i]; if(v==fa) continue;
        dfs_dp(v,u); cn++; 
        for(ll j=0;j<=mx;j++){
            for(ll k=0;k<=sn;k++) tmp[j][k]=tmp2[j][k]=0;
            for(ll k=0;k<=sn;k++) tmp[j][k]=g[u][j][k],g[u][j][k]=0;
            for(ll k=0;k<=sn;k++) tmp2[j][k]=g2[u][j][k],g2[u][j][k]=0;
        }
        for(ll j1=0;j1<=mx;j1++)
            for(ll k1=0;k1<=sn;k1++)
                for(ll j2=1;j2<=mxd[v]&&k1+j2<=val[u];j2++){
                    // printf("%lld %lld %lld %lld\n",u,j1,k1,j2);
                    if(j1) g[u][j1][k1+j2]=(g[u][j1][k1+j2]+f[v][j2]*tmp[j1][k1]%MOD)%MOD;
                    if(cn!=1) g[u][j2][k1+j2]=(g[u][j2][k1+j2]+f[v][j2]*tmp[j1][k1]%MOD*inv[cn-1]%MOD)%MOD;
                    else g[u][j2][k1+j2]=(g[u][j2][k1+j2]+f[v][j2]*tmp[j1][k1]%MOD)%MOD;
                    if(j1) g2[u][j1][k1+j2]=(g2[u][j1][k1+j2]+f[v][j2]*tmp2[j1][k1]%MOD)%MOD;
                    if(cn!=1) g2[u][j2][k1+j2]=(g2[u][j2][k1+j2]+tmp[j1][k1]*f[v][j2]%MOD*sz[v]%MOD*inv[cn-1]%MOD)%MOD;
                    else g2[u][j2][k1+j2]=(g2[u][j2][k1+j2]+tmp[j1][k1]*f[v][j2]%MOD*sz[v]%MOD)%MOD;
                }
        sn+=mxd[v]; mx=max(mx,mxd[v]);
        // printf("merge %lld->%lld\n",v,u);
        // for(ll j=0;j<=mxd[u];j++)
        //     for(ll v=0;v<g[u][j].size();v++) printf("g %lld %lld %lld %lld %lld\n",u,j,v,g[u][j][v],g2[u][j][v]);
    }
    for(ll j=1;j<=mxd[u];j++)
        for(ll v=0;v<g[u][j].size();v++){
            f[u][j]=(f[u][j]+g[u][j-1][v]*(j-1)%MOD*inv[v]%MOD)%MOD;
            f2[u][j]=(f2[u][j]+g2[u][j-1][v]*(j-1)%MOD*inv[v]%MOD)%MOD;
        }
    if(to[u].size()==1) f[u][1]=1,f2[u][1]=0;
    // for(ll j=1;j<=mxd[u];j++) printf("%lld %lld %lld %lld\n",u,j,f[u][j],f2[u][j]);
}
bool L(){
    ll c1=0;
    for(ll i=1;i<=n;i++){
        if(dgr[i]>2) return 0;
        if(dgr[i]==1) c1++;
    }
    return (c1==2);
}
void solveL(){
    printf("0\n");
}
void solveDP(){
    for(ll i=1;i<=n;i++) inv[i]=qp(i,MOD-2);
    dfs_tr(1,0);
    dfs_dp(1,0);
    for(ll i=2;i<=n;i++){
        ll p=sz[i];
        for(ll j=0;j<=mxd[i];j++) p=(p-f2[i][j]+MOD)%MOD;
        ans=(ans+p)%MOD;
    }
    for(ll j=0;j<=mxd[1];j++) ans=(ans-f2[1][j]+MOD)%MOD;
    printf("%lld\n",ans);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ll c,t; scanf("%lld %lld",&c,&t);
    for(ll i=1;i<=t;i++){
        input();
        if(L())
            solveL();
        else 
            solveDP();
    }
    return 0;
}