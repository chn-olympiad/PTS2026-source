#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m,c;
vector<int>G[N];
namespace sub1{
    int rt;
    int f(int x,int y){
        if(x==rt){
            if(y==rt)return 1;
            return 2;
        }else{
            if(x==y)return 1;
            if(y==rt)return 2;
            return 3;
        }
    }
    void solve(){
        for(int i=1;i<=n;i++)if(G[i].size()==n-1)rt=i;
        while(m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            vector<int>X,Y;
            if(ox==0)X={s};
            else{
                if(s==t)X={s};
                else if(s==rt||t==rt)X={s,t};
                else X={s,rt,t};
            }
            if(oy==0)Y={t};
            else{
                if(s==t)Y={s};
                else if(s==rt||t==rt)Y={s,t};
                else Y={s,rt,t};
            }
            int ans=0;
            for(int x:X)for(int y:Y)if(f(x,y)<=r)ans++;
            cout<<ans<<'\n';
        }
    }
}
namespace sub2{
    int son[N],fa[N],dep[N],sz[N],top[N];
    void dfs1(int u){
        sz[u]=1;
        for(auto v:G[u]){
            if(v==fa[u])continue;
            fa[v]=u,dep[v]=dep[u]+1;
            dfs1(v);
            sz[u]+=sz[v];
            if(sz[v]>sz[son[u]])son[u]=v;
        }
    }
    void dfs2(int u){
        if(son[u]){
            top[son[u]]=top[u];
            dfs2(son[u]);
        }
        for(auto v:G[u]){
            if(v==fa[u]||v==son[u])continue;
            top[v]=v;
            dfs2(v);
        }
    }
    int lca(int u,int v){
        while(top[u]!=top[v]){
            if(dep[top[u]]<dep[top[v]])swap(u,v);
            u=fa[top[u]];
        }
        if(dep[u]>dep[v])swap(u,v);
        return u;
    }
    int dis(int u,int v){
        return dep[u]+dep[v]-dep[lca(u,v)]*2;
    }
    void solve(){
        dep[1]=0;
        dfs1(1);
        dfs2(1);
        while(m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            if(ox==1&&oy==1){
                cout<<dis(s,t)+1<<'\n';
            }else if(ox==0&&oy==1){
                cout<<1<<'\n';
            }else if(ox==1&&oy==0){
                cout<<1<<'\n';
            }else{
                cout<<(s==t)<<'\n';
            }
        }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    cin>>m;
    if(c==1)return sub1::solve(),0;
    if(c==2)return sub2::solve(),0;
    return 0;
}