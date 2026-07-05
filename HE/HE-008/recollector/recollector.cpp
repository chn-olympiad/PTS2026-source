#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=5005;
const int mod=998244353;
int T;
int n;
int si[N];
int mxd[N];
vector<int> e[N];
ll ny[N];
ll f[N][N];
int be[N];
ll ksm(ll x,int y=mod-2){
    ll an=1;
    while(y){
        if(y&1)an=an*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return an;
}
void init(){
    const int n=5000;
    ny[0]=1;
    for(int i=1;i<=n;++i)ny[i]=ny[i-1]*i%mod;
    ny[n]=ksm(ny[n]);
    for(int i=n;i;--i){
        ll la=ny[i-1];
        ny[i-1]=ny[i]*i%mod;
        ny[i]=ny[i]*la%mod;
    }
}
ll ans;
ll g[N],h[N];
void dfs(int no,int fa){
    mxd[no]=1;
    si[no]=1;
    int mxs=0;
    for(int to:e[no]){
        if(to==fa)continue;
        dfs(to,no);
        mxd[no]=max(mxd[no],mxd[to]+1);
        mxs+=mxd[to];
        si[no]+=si[to];
    }
    if(si[no]==1){
        f[no][1]=1;
        be[no]=1;
        return;
    }
    memset(g,0,sizeof(ll)*(mxs+1));
    mxs=0;
    g[0]=1;
    for(int to:e[no]){
        if(to==fa)continue;
        for(int i=0;i<=mxs;++i){
            if(!g[i])continue;
            for(int j=1;j<=mxd[to];++j){
                h[i+j]=(h[i+j]+g[i]*f[to][j])%mod;
            }
        }
        mxs+=mxd[to];
        memcpy(g,h,sizeof(ll)*(mxs+1));
        memset(h,0,sizeof(ll)*(mxs+1));
    }
    ans=(ans+si[no]-1)%mod;
    for(int to:e[no]){
        if(to==fa)continue;
        const int lm=mxd[to];
        memcpy(h,g+be[to],sizeof(ll)*(mxs-lm+1));
        const ll bas=ksm(f[to][be[to]]);
        for(int i=0;i<=mxs-lm;++i){
            h[i]=h[i]*bas%mod;
            for(int j=be[to]+1;j<=lm;++j){
                if(i+j-be[to]>mxs-lm)break;
                h[i+j-be[to]]=(h[i+j-be[to]]-h[i]*f[to][j]%mod+mod)%mod;
            }
        }
        for(int i=0;i<=mxs-lm;++i){
            if(!h[i])continue;
            for(int j=1;j<=lm;++j){
                ll p=j*h[i]%mod*ny[i+j]%mod*f[to][j]%mod;
                f[no][j+1]=(f[no][j+1]+p)%mod;
                ans=(ans-p*si[to]%mod+mod)%mod;
            }
        }
        memset(h,0,sizeof(ll)*(mxs-lm+1));
    }
    be[no]=mxd[no];
    for(int i=1;i<=mxd[no];++i){
        if(f[no][i]){
            be[no]=i;
            break;
        }
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    cin>>T;
    init();
    while(T--){
        cin>>n;
        for(int i=1;i<=n;++i){
            memset(f[i],0,sizeof(ll)*(n+1));
            e[i].clear();
            si[i]=mxd[i]=0;
        }
        for(int i=1;i<n;++i){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        ans=0;
        dfs(1,0);
        cout<<ans<<'\n';
    }
    return 0;
}
/*
g++ -o recollector recollector.cpp -O2 -std=c++14 && time ./recollector
*/