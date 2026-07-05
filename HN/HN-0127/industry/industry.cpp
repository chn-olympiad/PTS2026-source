#include<bits/stdc++.h>
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x)
const int maxn=1e5+10;
int o,n,m;
vector<int> g[maxn];
namespace Solve1{
    int rt;
    vector<int> path(int x,int y){
        if(x!=rt&&y!=rt) return {x,rt,y};
        if(x==y) return {x};
        return {x,y}; 
    }
    int rk(int x,int y){
        if(x==rt) return (y!=rt)+1;
        if(y==x) return 1;
        if(y==rt) return 2;
        return 3;
    }
    void solve(){
        for(int i=1;i<=n;i++) if((int)g[i].size()==n-1) rt=i;
        cin>>m;
        while(m--){
            int x,y,f1,f2,z,res=0;
            cin>>x>>y>>f1>>f2>>z;
            vector<int> S,T;
            if(!f1) S.pb(x);
            else S=path(x,y);
            if(!f2) T.pb(y);
            else T=path(x,y);
            for(int u:S) for(int v:T) res+=(rk(u,v)<=z);
            cout<<res<<endl;
        }
    }
}
namespace Solve2{
    int f[maxn][19],dep[maxn];
    void dfs(int u,int fa){
        f[u][0]=fa,dep[u]=dep[fa]+1;
        for(int i=1;i<=18;i++) f[u][i]=f[f[u][i-1]][i-1];
        for(int v:g[u]) if(v!=fa) dfs(v,u);
    }
    int lca(int u,int v){
        if(dep[u]<dep[v]) swap(u,v);
        int d=dep[u]-dep[v];
        for(int i=18;~i;i--) if((d>>i)&1) u=f[u][i];
        if(u==v) return u;
        for(int i=18;~i;i--) if(f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
        return f[u][0];
    }
    int dis(int u,int v){
        return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
    }
    void solve(){
        cin>>m,dfs(1,1);
        while(m--){
            int x,y,f1,f2,z;
            cin>>x>>y>>f1>>f2>>z;
            if(f1&&f2) cout<<dis(x,y)<<endl;
            else if(f1||f2) cout<<1<<endl;
            else cout<<(x==y)<<endl;
        }
    }
}
namespace Solve3{
    int dep[maxn];
    vector<int> vec[maxn];
    void dfs(int u,int fa){
        for(int v:g[u]){
            if(v==fa) continue;
            dfs(v,u),vec[u].pb(1);
            for(int x:vec[v]) vec[u].pb(x+1);
        }
        sort(vec[u].begin(),vec[u].end(),greater<int>());
    }
    void solve(){
        cin>>m;
        while(m--){
            int x,y,f1,f2,r,rk=1;
            cin>>x>>y>>f1>>f2>>r,dfs(x,x);
            // for(int i=1;i<=n;i++){
            //     cerr<<i<<":"<<endl;
            //     for(int x:vec[i]) cerr<<x<<" ";
            //     cerr<<endl;
            // }
            for(int i=1;i<=n;i++) rk+=(vec[i]>vec[y]);
            // cerr<<rk<<endl;
            cout<<(rk<=r)<<endl;
            for(int i=1;i<=n;i++) vec[i].clear();
        }
    }
}
void solve(){
    cin>>n;
    for(int i=1,u,v;i<n;i++) cin>>u>>v,g[u].pb(v),g[v].pb(u);
    if(o==1) Solve1::solve();
    if(o==2) Solve2::solve();
    if(5<=o&&o<=8) Solve3::solve();
}
int main(){
    FileIO("industry");
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    cin>>o;
    while(t--) solve();
    return 0;
}