#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
#define pb push_back
typedef long long ll;
constexpr int N=505,mod=998244353;
inline ll qpow(ll a,ll b){ll c=1;while(b){if(b&1)c=c*a%mod;a=a*a%mod;b>>=1;}return c;}
int _case,T,n,mxh[N],siz[N];
vector<int> e[N];
ll f[N][N],iv[N];
bool z[N];
inline void write(ll x,char ed=' '){
    x=(x%mod+mod)%mod;
    rep(i,0,100)rep(j,1,100)if(x==i*qpow(j,mod-2)%mod){
        if(i%j==0)cout<<i/j<<ed;
        else cout<<i<<"/"<<j<<ed;
        return;
    }
    cout<<x<<" err\n";
    return;
}
inline void dfs0(int u,int from){
    mxh[u]=siz[u]=0;
    for(int v:e[u])if(v!=from){
        dfs0(v,u);
        siz[u]+=siz[v];
        mxh[u]=max(mxh[u],mxh[v]);
    }
    siz[u]++;
    mxh[u]++;
}
inline void dfs1(int u,int from){
    vector<vector<ll>> g(siz[u]+1),g2(siz[u]+1);
    rep(i,0,siz[u])g[i].resize(i+1),g2[i].resize(i+1);
    rep(i,0,siz[u])rep(j,0,i)g2[i][j]=0;
    g2[0][0]=1;
    for(int v:e[u])if(v!=from){
        dfs1(v,u);
        rep(i,0,siz[u])z[i]=0;
        rep(i,0,siz[u])rep(j,0,i){
            g[i][j]=g2[i][j];
            if(g[i][j])z[i]=1;
        }
        rep(i,0,siz[u])rep(j,0,i)g2[i][j]=0;
        rep(k,1,mxh[v]){
            if(f[v][k]==0)continue;
            rep(i,0,siz[u]-k){
                if(z[i]==0)continue;
                ll inv=iv[i+k];
                ll tmp=0;
                rep(j,0,min(i,mxh[u])){
                    g2[i+k][j]=(g2[i+k][j]+g[i][j]*i%mod*inv%mod*f[v][k]%mod)%mod;
                    tmp=(tmp+g[i][j]*k%mod*inv%mod*f[v][k]%mod)%mod;
                }
                g2[i+k][k]=(g2[i+k][k]+tmp)%mod;
            }
        }
    }
    rep(i,0,siz[u])rep(j,0,i)f[u][j+1]=(f[u][j+1]+g2[i][j])%mod;
    // cout<<u<<"   ";rep(j,1,mxh[u])cout<<' '<<j<<':',write(f[u][j]);cout<<"\n";
}
ll pl[N][N],pr[N][N],temp[N];
int id[N];
inline void merge(ll* h,ll* f,int n,ll* g,int m){//f*=g
    rep(i,0,n+m){
        h[i]=0;
        rep(j,0,i){
            if(j>n||i-j>m)continue;
            h[i]=(h[i]+f[j]*g[i-j])%mod;
        }
    }
}
ll ans;
inline void dfs2(int u,int from){
    for(int v:e[u])if(v!=from)dfs2(v,u);
    rep(i,0,siz[u])pl[0][i]=0;
    pl[0][0]=1;
    int tt=0,le=0;
    for(auto it=e[u].begin();it!=e[u].end();it++){
        int v=*it;
        if(v==from)continue;
        id[v]=++tt;
        merge(pl[tt],pl[tt-1],le,f[v],mxh[v]);
        le+=mxh[v];
        // if(u==5){
        //     rep(i,0,le)cout<<pl[tt][i]<<' ';cout<<'\n';
        // }
    }
    le=0;
    rep(i,0,siz[u])pr[tt+1][i]=0;
    pr[tt+1][0]=1;
    for(auto it=e[u].rbegin();it!=e[u].rend();it++){
        int v=*it;
        if(v==from)continue;
        tt=id[v];
        merge(pr[tt],pr[tt+1],le,f[v],mxh[v]);
        le+=mxh[v];
        // if(u==5){
        //     rep(i,0,le)cout<<pr[tt][i]<<' ';cout<<'\n';
        // }
    }
    le=0;
    for(int v:e[u])if(v!=from){
        merge(temp,pl[id[v]-1],le,pr[id[v]+1],siz[u]-le);
        // cout<<id[v]-1<<' '<<id[v]+1<<'\n';
        // rep(i,0,siz[u])cout<<pl[id[v]-1][i]<<' ';cout<<"\n";
        // rep(i,0,siz[u])cout<<pr[id[v]+1][i]<<' ';cout<<"\n";
        // cout<<u<<" "<<v<<":\n";
        // rep(i,0,siz[u])cout<<temp[i]<<" ";cout<<"\n";
        le+=mxh[v];
        rep(i,0,siz[u])rep(j,1,mxh[v]){
            ans=(ans+temp[i]*f[v][j]%mod*i%mod*iv[i+j]%mod*siz[v]%mod)%mod;
        }
    }
}
inline void mian(){
    cin>>n;
    rep(i,1,n)iv[i]=qpow(i,mod-2);
    rep(i,1,n)e[i].clear();
    memset(f,0,sizeof(f));
    rep(i,1,n-1){
        int u,v;
        cin>>u>>v;
        e[u].pb(v);
        e[v].pb(u);
    }
    dfs0(1,0);
    dfs1(1,0);
    ans=0;
    dfs2(1,0);
    cout<<(ans+mod)%mod<<"\n";
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>_case>>T;
    while(T--)mian();
    return 0;
}