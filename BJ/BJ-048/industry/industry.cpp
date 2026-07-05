#include <bits/stdc++.h>
#include "starmap.h"
#define rep(i,a,b,c)    for(int i=(a);i<=(b);i+=(c))
#define per(i,a,b,c)    for(int i=(a);i>=(b);i-=(c))
#define int long long
#define i32 signed
#define pb push_back
#define vint vector<int>
#define pii pair<int,int>
#define vpii vector<pii>
using namespace std;
bool Mbe;

const int mod=998244353;
const int maxn=1.2e5;
const int inf=(sizeof(int)==4?0x3f3f3f3f:0x3f3f3f3f3f3f3f3f);

int fpow(int x,int y){
    int ret=1;
    for(;y;y>>=1,x=1ll*x*x%mod) if(y&1) ret=1ll*ret*x%mod;
    return ret;
}
template<typename T> void chkmin(T &x,const T y){    x=(x<y?x:y);}

vint adj[maxn];
int tid,n;

namespace Sub1{
    void main(int rt){
        int q;cin>>q;
        auto f=[&](int x,int y){
            if(x==rt)   return (y==rt?1:2);
            if(y==rt)   return 2;
            return (x==y?1:3);
        };
        // cerr<<f(1,2)<<endl;
        while(q--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            // cerr<<"O.o"<<ox<<" "<<
            vint X,Y;
            if(!ox) X.pb(s);
            else{
                X.pb(s);if(s!=t)    X.pb(t);
                if(s!=rt && t!=rt && s!=t)  X.pb(rt);
            }
            if(!oy) Y.pb(t);
            else{
                Y.pb(s);if(s!=t)    Y.pb(t);
                if(s!=rt && t!=rt && s!=t)  Y.pb(rt);
            }
            int ans=0;
            for(auto x:X)   for(auto y:Y)   ans+=(f(x,y)<=r);
            cout<<ans<<'\n';
        }
        exit(0);
    }
};
namespace Sub2{
    int fa[maxn][22],dep[maxn];
    void dfs(int u,int ff){
        fa[u][0]=ff;dep[u]=dep[ff]+1;
        rep(i,1,20,1)   fa[u][i]=fa[fa[u][i-1]][i-1];
        for(auto v:adj[u])  if(v!=ff)   dfs(v,u);
    }
    int lca(int u,int v){
        if(dep[u]<dep[v])   swap(u,v);
        while(dep[u]>dep[v])    u=fa[u][__lg(dep[u]-dep[v])];
        if(u==v)    return u;
        per(i,20,0,1)   if(fa[u][i]!=fa[v][i])  u=fa[u][i],v=fa[v][i];
        return fa[u][0];
    }
    void main(){
        // rep
        // shu shang dis
        dfs(1,0);
        // cerr<<"QWQ"<<endl;
        int q;cin>>q;
        while(q--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            if(!ox && !oy)  cout<<(s==t)<<'\n';
            else if(!ox && oy){
                cout<<"1\n";
            }else if(ox && !oy){
                cout<<"1\n";
            }else{
                cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
            }
        }
        exit(0);
    }
};
using i128=__int128;
using ui128=__uint128_t;
template<typename T> vector<T> operator+(const vector<T> &x,const vector<T> &y){
    vector<T> ret(max(x.size(),y.size()));
    rep(i,0,(int)x.size()-1,1)   ret[i]+=x[i];
    rep(i,0,(int)y.size()-1,1)   ret[i]+=y[i];
    return ret;
}
namespace Subn2{
    const int max2=2020;
    const int B=131;
    int f[max2][max2],ff[max2][max2];
    vector<ui128> g[max2],h[max2];
    int ha[max2],ccn[max2];
    void dfs(int u,int fa){
        for(auto v:adj[u])  if(v!=fa)   dfs(v,u);
        if(adj[u].size()==1 && fa){    g[u]={1};h[u]={1};return ;}
        for(auto v:adj[u])  if(v!=fa)   g[u]=g[u]+g[v];
        g[u].pb(0);h[u].resize(g[u].size());
        per(i,g[u].size()-1,1,1)    h[u][i]=g[u][i-1],g[u][i]+=g[u][i-1];
        h[u][0]=0;
    }
    void main(){
        int q;cin>>q;
        // cerr<<"!!"<<q<<endl;
        // exit(0);
        while(q--){
            int i,t,ox,oy,r;cin>>i>>t>>ox>>oy>>r;
            rep(j,1,n,1)    g[j].clear(),h[j].clear(),ccn[j]=0;
            dfs(i,0);
            // rep(j,1,n,1)    swap(g[j],h[j]);
            rep(j,1,n,1){
                while(!g[j].back()) g[j].pop_back();
                // ha[j]=1;
                // for(auto x:g[j])    ha[j]=((i128)ha[j]*B+x)%mod;
            }
            auto cmp=[&](int x,int y)->bool{
                if(g[x].size()!=g[y].size())  return g[x].size()<g[y].size();
                // if(ha[x]==ha[y])    return 0;
                per(j,g[x].size()-1,0,1)   if(g[x][j]!=g[y][j]) return g[x][j]<g[y][j];
                return 0;
            };
            int chi=1;
            rep(i,1,n,1){
                chi+=cmp(t,i);
            }
            // if(i==1343 && t==706){
                // cerr<<"!!"<<t<<" "<<r<<" "<<chi<<endl;
            // }
            // cerr<<"!!!"<<chi<<endl;
            cout<<(chi<=r)<<'\n';
        }
        exit(0);
    }
};

bool Med;
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cerr<<"Used:"<<fixed<<setprecision(2)<<" "<<(&Mbe-&Med)/1048576.0<<endl;
    cin>>tid>>n;  
    rep(i,2,n,1){    int u,v;cin>>u>>v;adj[u].pb(v);adj[v].pb(u);} 
    if(tid==2)  Sub2::main();
    rep(i,1,n,1)    if(adj[i].size()==n-1)  Sub1::main(i);
    Subn2::main();
    // cerr<<ad
    return 0;
}
