//change root and area modifition on the tree -> splay
#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
const int N=1e5+5;
int n,m;
int dep[N],siz[N],fa[N],son[N],top[N];
vector <int> e[N];
struct Op{
    int s,t,ox,oy,r;
}op[N];
void dfs1(int u,int f){
    dep[u]=dep[f]+1;
    siz[u]=1;
    fa[u]=f;
    for(int i=0;i<e[u].size();i++){
        int v=e[u][i];
        if(v==f) continue;
        dfs1(v,u);
        siz[u]+=siz[v];
        if(siz[son[u]]<siz[v]) son[u]=v;
    }
}
void dfs2(int u,int t){
    top[u]=t;
    if(!son[u]) return; 
    dfs2(son[u],t);
    for(int i=0;i<e[u].size();i++){
        int v=e[u][i];
        if(v==fa[u]||v==son[u]) continue;
        dfs2(v,v);
    }
}
int LCA(int x,int y){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        x=fa[top[x]];
        // cerr<<x<<' '<<y<<'\n';
    }
    return dep[x]<dep[y]?x:y;
}
namespace Sol_A{
    int rt;
    int gf(int x,int y,int r){
        int f=r+1;
        if(x==y) f=1;
        else if(x==rt&&y!=rt||x!=rt&&y==rt) f=2;
        else if(x!=rt&&y!=rt) f=3;
        return f;
    }
    void solve(){
        for(int i=1;i<=n;i++){
            if(e[i].size()>1){
                rt=i;
                break;
            }
        }
        dfs1(rt,0);
        dfs2(rt,rt);
        // cerr<<rt<<'\n';
        for(int i=1;i<=m;i++){
            int ans=0,f,x,y;
            int r=op[i].r;
            if(op[i].ox==0&&op[i].oy==0){
                x=op[i].s;
                y=op[i].t;
                f=gf(x,y,r);
                if(f<=r) ans++;
            }
            else if(op[i].ox==0&&op[i].oy==1){
                x=op[i].s;
                y=op[i].t;
                int lca=LCA(x,y);
                // cerr<<x<<' '<<y<<' '<<lca<<'\n';
                while(dep[y]>=dep[lca]){
                    // cerr<<y<<'\n';
                    f=gf(x,y,r);
                    if(f<=r) ans++;
                    y=fa[y];
                }
                y=op[i].s;
                while(dep[y]>dep[lca]){
                    // cerr<<y<<'\n';
                    f=gf(x,y,r);
                    if(f<=r) ans++;
                    y=fa[y];
                }
            }
            else if(op[i].ox==1&&op[i].oy==0){
                x=op[i].s;
                y=op[i].t;
                int lca=LCA(x,y);
                while(dep[x]>=dep[lca]){
                    f=gf(x,y,r);
                    if(f<=r) ans++;
                    x=fa[x];
                }
                x=op[i].t;
                while(dep[x]>dep[lca]){
                    f=gf(x,y,r);
                    if(f<=r) ans++;
                    x=fa[x];
                }
            }
            else if(op[i].ox==1&&op[i].oy==1){
                x=op[i].s;
                y=op[i].t;
                vector <int> xx,yy;
                int lca=LCA(x,y);
                while(dep[x]>=dep[lca]){
                    xx.push_back(x);
                    x=fa[x];
                }
                x=op[i].t;
                while(dep[x]>dep[lca]){
                    xx.push_back(x);
                    x=fa[x];
                }
                while(dep[y]>=dep[lca]){
                    yy.push_back(y);
                    y=fa[y];
                }
                y=op[i].s;
                while(dep[y]>dep[lca]){
                    yy.push_back(y);
                    y=fa[y];
                }
                for(auto p:xx){
                    for(auto q:yy){
                        f=gf(p,q,r);
                        if(f<=r) ans++;
                    }
                }
            }
            printf("%d\n",ans);
        }
    }
}
namespace Sol_r_1{
    void solve(){
        dfs1(1,0);
        dfs2(1,1);
        for(int i=1;i<=m;i++){
            if(op[i].ox==0&&op[i].oy==0&&op[i].s!=op[i].t) printf("0\n");
            else if((op[i].ox&op[i].oy)==0) printf("1\n");
            else{
                int s=op[i].s;
                int t=op[i].t;
                int lca=LCA(s,t);
                printf("%d\n",dep[s]+dep[t]-2*dep[lca]+1);

            }
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,u,v;
    scanf("%d%d",&c,&n);
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    scanf("%d",&m);
    bool flag_ox_0=1;
    for(int i=1;i<=m;i++){
        scanf("%d%d%d%d%d",&op[i].s,&op[i].t,&op[i].ox,&op[i].oy,&op[i].r);
        if(op[i].ox==1) flag_ox_0=0;
    }
    if(c==1) Sol_A::solve();
    else if(c==2) Sol_r_1::solve();

    return 0;
}
/*
1
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/