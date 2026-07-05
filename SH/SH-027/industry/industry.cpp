#include<bits/stdc++.h>
#define N 100009
#define ull unsigned long long
#define p 998244353ll
using namespace std;
vector<int> g[N];
int n,m;
namespace AAA{
    int deg[N],rt;
    int f(int x,int y){
        if(x==y)return 1;
        if(x==rt)return 2;
        if(y==rt)return 2;
        return 3;
    }
    bool chk(int x,int y,int z,bool o){
        if(!o)return (z==x);
        if(z==x||z==y)return 1;
        if(z==rt&&x!=y)return 1;
        return 0;
    }
    void solve(){
        cin>>n;
        for(int i=1;i<=n;i++)g[i].clear(),deg[i]=0;
        for(int i=1,x,y;i<n;i++)cin>>x>>y,g[x].push_back(y),g[y].push_back(x),++deg[x],++deg[y];
        rt=max_element(deg+1,deg+n+1)-deg;
        cin>>m;
        for(int i=1;i<=m;i++){
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            int ans=0;
            int t[3]={x,y,rt};
            sort(t,t+3);int tt=unique(t,t+3)-t;
            for(int i=0;i<tt;i++){
                if(!chk(x,y,t[i],ox))continue;
                for(int j=0;j<tt;j++){
                    if(!chk(y,x,t[j],oy))continue;
                    ans+=(f(t[i],t[j])<=r);
                }
            }
            cout<<ans<<"\n";
        }
    }
}
namespace BBB{
    int lb[N],fa[N],dep[N];
    void dfs(int u){
        dep[u]=dep[fa[u]]+1;
        int x=fa[u],y=lb[x],z=lb[y];
        lb[u]=(dep[x]-dep[y]==dep[y]-dep[z])?z:x;
        for(int v:g[u]){
            if(v==fa[u])continue;
            fa[v]=u;dfs(v);
        }
    }
    int lca(int x,int y){
        if(dep[x]<dep[y])swap(x,y);
        while(dep[x]>dep[y]){
            if(dep[lb[x]]>=dep[y])x=lb[x];
            else x=fa[x];
        }
        while(x^y){
            if(lb[x]^lb[y])x=lb[x],y=lb[y];
            else x=fa[x],y=fa[y];
        }
        return x;
    }
    void solve(){
        cin>>n;
        for(int i=1;i<=n;i++)g[i].clear();
        for(int i=1,x,y;i<n;i++)cin>>x>>y,g[x].push_back(y),g[y].push_back(x);
        dfs(1);
        cin>>m;
        for(int i=1;i<=m;i++){
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            if(!ox&&!oy){
                cout<<(x==y)<<"\n";
            }
            else if(ox&&oy){
                cout<<dep[x]+dep[y]-2*dep[lca(x,y)]+1<<"\n";
            }
            else{
                cout<<1<<"\n";
            }
        }
    }
}
namespace CCC{
    int dep[N],fa[N],rk[N],sz[N];
    ull hsh[N],a[N];
    ull seed;
    int rt;
    ull rnd(){
        seed^=seed<<7;
        seed^=seed>>13;
        seed^=seed<<5;
        return seed;
    }
    void dfs(int u){
        dep[u]=0;
        int cnt=0;
        hsh[u]=0;
        sz[u]=1;
        for(int v:g[u]){
            if(v==fa[u])continue;
            fa[v]=u;dfs(v);hsh[u]+=hsh[v];sz[u]+=sz[v];
            dep[u]=max(dep[u],dep[v]);++cnt;
        }
        dep[u]++;
        hsh[u]++;hsh[u]%=p;
        hsh[u]=hsh[u]*a[dep[u]]%p;
        hsh[u]=hsh[u]*a[cnt]%p;
        hsh[u]=hsh[u]*hsh[u]%p;
    }
    bool cmp(int x,int y){
        if(dep[x]>dep[y])return 1;
        if(dep[x]<dep[y])return 0;
        if(hsh[x]==hsh[y])return 0;
        if(rk[x]&&rk[y])return rk[x]<rk[y];
        int xx=(x!=rt),yy=(y!=rt);
        while(xx<g[x].size()&&yy<g[y].size()){
            if(hsh[g[x][xx]]==hsh[g[y][yy]]){
                ++xx;++yy;
            }
            else{
                return cmp(g[x][xx],g[y][yy]);
            }
        }
        return (xx!=g[x].size());
    }
    vector<int> Q[N];
    void solve(){
        cin>>n;seed=n;
        for(int i=0;i<=n;i++)a[i]=rnd()%p;
        for(int i=1,x,y;i<n;i++)cin>>x>>y,g[x].push_back(y),g[y].push_back(x);
        cin>>m;
        for(int _=1;_<=m;_++){
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            rt=x;fa[rt]=0;dfs(x);
            for(int i=1;i<=dep[x];i++)Q[i].clear();
            for(int i=1;i<=n;i++)Q[dep[i]].push_back(i),rk[i]=0;
            for(int i=1;i<=dep[y];i++){
                for(int x:Q[i]){
                    sort(g[x].begin(),g[x].end(),cmp);
                }
                sort(Q[i].begin(),Q[i].end(),cmp);
                int t=0;
                for(int j=0;j<Q[i].size();j++){
                    if(!j||(hsh[Q[i][j]]!=hsh[Q[i][j-1]]))t=j+1;
                    rk[Q[i][j]]=t;
                }
            }
            int ans=rk[y];
            for(int i=dep[y]+1;i<=dep[x];i++)ans+=Q[i].size();
            cout<<(ans<=r)<<"\n";
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int C;cin>>C;
    if(C==1)AAA::solve();
    else if(C==2)BBB::solve();
    else CCC::solve();
    return 0;
}