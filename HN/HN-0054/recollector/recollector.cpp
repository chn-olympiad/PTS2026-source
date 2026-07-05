#include<bits/stdc++.h>
using namespace std;

using ll = long long;
using ull =unsigned long long;

#define mp make_pair
#define eb emplace_back
#define ep emplace
#define popc __builtin_popcount
#define ffor(i,l,r) for(int i=(l),_=(r);i<=_;i++)
#define rfor(i,r,l) for(int i=(r),_=(l);i>=_;i--)

constexpr int N=5e3+100;
constexpr int mod = 998244353;
ll inv[N];
void init(int n){
    inv[1]=1;
    ffor(i,2,n)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
}
ll n,mxd[N],f[N][N],g[N][N],ans[N],fa[N],tmp[N];
vector<int>e[N];
ll qpow(ll a,ll b){
    ll ret=1;
    while(b){
        if(b&1)ret=ret*a%mod;
        a=a*a%mod,b>>=1;
    }
    return ret;
}
void dfs(int u,int fath){
    ll sum=0,son=0;
    fa[u]=fath,mxd[u]=1,g[u][0]=1;
    for(auto v:e[u]){
        if(v==fath)continue;
        dfs(v,u),mxd[u]=max(mxd[v]+1,mxd[u]),son++;
        ffor(i,0,sum+mxd[v])tmp[i]=0;
        ffor(i,0,sum)ffor(j,1,mxd[v])(tmp[i+j]+=g[u][i]*f[v][j])%=mod;
        sum+=mxd[v];
        ffor(i,0,sum)g[u][i]=tmp[i];
        // cerr<<"u:"<<u<<" v:"<<v<<'\n';
        // cerr<<"g:";
        // ffor(i,0,sum)cerr<<g[u][i]<<' ';
        // cerr<<'\n';
    }
    for(auto v:e[u]){
        if(v==fath)continue;
        ffor(i,0,sum-mxd[v])tmp[i]=0;
        rfor(i,sum,mxd[v]){
            ll op = g[u][i]*qpow(f[v][mxd[v]],mod-2)%mod;
            // cerr<<"op:"<<op<<" g:"<<g[u][i]<<'\n';
            tmp[i-mxd[v]]=op;
            ffor(j,1,mxd[v])(g[u][i-mxd[v]+j]-=f[v][j]*op)%=mod;
            // cerr<<"u:"<<u<<" v:"<<v<<'\n';
            // cerr<<"g:";
            // ffor(i,0,sum)cerr<<g[u][i]<<' ';
            // cerr<<'\n';
        }
        // cerr<<"u:"<<u<<" v:"<<v<<'\n';
        // cerr<<"tmp:";
        // ffor(i,0,sum-mxd[v])cerr<<tmp[i]<<' ';
        // cerr<<'\n';
        ffor(i,0,sum-mxd[v])ffor(j,1,mxd[v]){
            auto op =tmp[i]*f[v][j]%mod*j%mod*inv[i+j]%mod;
            ans[v]+=op,f[u][j+1]+=op;
        }
        ffor(i,0,sum-mxd[v])ffor(j,1,mxd[v])(g[u][i+j]+=tmp[i]*f[v][j])%=mod;
    }
    ffor(i,0,mxd[u])f[u][i]%=mod;
    if(!son)f[u][1]=1;
    // cerr<<"u:"<<u<<" sum:"<<sum<<'\n';
    // cerr<<"f:";
    // ffor(i,0,mxd[u])cerr<<f[u][i]<<' ';
    // cerr<<'\n';
    // cerr<<"g:";
    // ffor(i,0,sum)cerr<<g[u][i]<<' ';
    // cerr<<'\n';
}
void clear(){
    ffor(i,0,n){
        ffor(j,0,n)f[i][j]=0;
        ffor(j,0,n)g[i][j]=0;
        e[i].clear(),mxd[i]=ans[i]=fa[i]=0;
    }
}
void solve(){
    cin>>n;
    ffor(i,2,n){
        int u,v;
        cin>>u>>v;
        e[u].eb(v),e[v].eb(u);
    }
    dfs(1,0);
    ll out =0;
    ffor(i,1,n){
        int u=i;
        while(u!=1)out+=(1-ans[u]),u=fa[u];
    }
    cout<<(out%mod+mod)%mod<<'\n';
}
int main(){
    #ifndef mydebug
        freopen("recollector.in","r",stdin);
        freopen("recollector.out","w",stdout);
    #endif
    init(5e3);
    int c,T;
    cin>>c>>T;
    while(T--)solve(),clear();
    return 0;
}
//recollector
//g++ -O2 recollector.cpp -o recollector -Wall -Wextra -fsanitize=address,leak,undefined -Dmydebug -std=c++14 
// time ./recollector < recollector.in > recollector.out
//g++ -O2 recollector.cpp -o recollector -std=c++14 && time ./recollector
//diff recollector.out recollector.ans -b -q