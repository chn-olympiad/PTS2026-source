#include <bits/stdc++.h>
using namespace std;
bool __st__;
const int N=1e5+10;
#define endl '\n'
int n,m;
struct edge{
    int v,nxt;
}es[N*2];
int head[N],gcnt;
void add_edge(int u,int v){
    es[++gcnt]={v,head[u]};head[u]=gcnt;
}
namespace HVP{
    int pre[N],siz[N],mxs[N],dep[N],top[N];
    void dfs1(int u,int fa){
        pre[u]=fa;dep[u]=dep[fa]+1;siz[u]=1;
        for(int i=head[u];i;i=es[i].nxt){
            int v=es[i].v;
            if(v==fa) continue;
            dfs1(v,u);
            siz[u]+=siz[v];
            if(siz[v]>siz[mxs[u]]) mxs[u]=v;
        }
    }
    void dfs2(int u,int tp){
        top[u]=tp;
        if(mxs[u]) dfs2(mxs[u],tp);
        for(int i=head[u];i;i=es[i].nxt){
            int v=es[i].v;
            if(v==pre[u]||v==mxs[u]) continue;
            dfs2(v,v);
        }
    }
    int lca(int x,int y){
        while(top[x]!=top[y]){
            if(dep[top[x]]<dep[top[y]]) swap(x,y);
            x=pre[top[x]];
        }
        return dep[x]<dep[y]?x:y;
    }
    int dis(int x,int y){
        return dep[x]+dep[y]-2*dep[lca(x,y)];
    }
}
namespace juhua{
    bool vis[N];
    int rt=0;
    int get(int x,int y){
        if(x==y) return 1;
        if(x==rt){
            return 2;
        }
        if(y==rt){
            return 2;
        }
        return 3;
    }
    void solve(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            if(vis[u]){
                rt=u;
            }
            if(vis[v]){
                rt=v;
            }
            vis[u]=1;
            vis[v]=1;
        }
        cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            int res=0;
            vector<int> X,Y;
            if(s==t){
                X.push_back(s);
                Y.push_back(t);
            }else{ 
                if(ox==0){
                    X.push_back(s);
                }else{
                    X.push_back(s);
                    X.push_back(rt);
                    X.push_back(t);
                }
                if(oy==0){
                    Y.push_back(t);
                }else{
                    Y.push_back(s);
                    Y.push_back(rt);
                    Y.push_back(t);
                }
                X.erase(unique(X.begin(),X.end()),X.end());
                Y.erase(unique(Y.begin(),Y.end()),Y.end());
            }
            for(auto x:X){
                for(auto y:Y){
                    res+=get(x,y)<=r;
                }
            }
            printf("%d\n",res);
        }
    }
}
namespace req1{
    void solve(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            add_edge(u,v);
            add_edge(v,u);
        }
        HVP::dfs1(1,0);
        HVP::dfs2(1,1);
        cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                printf("%d\n",s==t?1:0);
            }else if(ox==0||oy==0){
                puts("1");
            }else{
                printf("%d\n",HVP::dis(s,t)+1);
            }
        }
    }
}
bool __ed__;
int main(){
    cerr<<abs(&__st__-&__ed__)/1024.0/1024.0<<endl;
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int __id__;
    cin>>__id__;
    if(__id__==1){
        juhua::solve();
    }else if(__id__==2){
        req1::solve();
    }
    cerr<<clock()<<endl;
    return 0;
}