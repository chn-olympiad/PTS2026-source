#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+5;
int O;
int n,Q;
struct edge{int v,next;}e[maxn<<1];int head[maxn],cnt;
inline void add(int u,int v){
    e[++cnt]=(edge){v,head[u]};
    head[u]=cnt;
}
int dep[maxn],fa[maxn],son[maxn],siz[maxn];
vector<int>o[maxn];int h[maxn];
inline void dfs(int u,int F){
    siz[u]=1;
    for(int i=head[u];i;i=e[i].next){
        int v=e[i].v;
        if(v==F) continue;
        dep[v]=dep[u]+1;
        fa[v]=u;dfs(v,u);
        siz[u]+=siz[v];
        if(siz[son[u]]<siz[v]) son[u]=v;
        o[u].push_back(h[u]);
    }
    if(siz[u]==1) h[u]=1;
    else{
        sort(o[u].begin(),o[u].end(),greater<int>());
        h[u]=o[u][0]+1;
    }
}
int top[maxn];
inline void dfs1(int u){
    top[u]=(u==son[fa[u]]?top[fa[u]]:u);
    if(son[u]) dfs1(son[u]);
    for(int i=head[u];i;i=e[i].next){
        int v=e[i].v;
        if(v==fa[u]||v==son[u]) continue;
        dfs1(v);
    }
}
inline int Lca(int u,int v){
    for(;top[u]!=top[v];){
        if(dep[top[u]]<dep[top[v]]) swap(u,v);
        u=fa[top[u]];
    }
    if(dep[u]>dep[v]) swap(u,v);
    return u;
}
inline int Dist(int u,int v){
    return dep[u]+dep[v]-2*dep[Lca(u,v)];
}
inline void solve1(){
    int pp=1,ct=0;
    for(int i=head[1];i;i=e[i].next){
        ++ct;
    }
    if(ct==1) pp=e[head[1]].v;
    scanf("%d",&Q);
    for(int o1,o2,s,t,r;Q;--Q){
        scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
        int ans=0;
        if(s==t) ans=1;
        else if(s==pp){
            if(o1==0&&o2==0){
                if(r==1) ans=0;
                else ans=1;
            }
            else if(o1==0&&o2==1){
                if(r==1) ans=1;
                else ans=2;
            }
            else if(o1==1&&o2==0){
                if(r==1) ans=1;
                else ans=2;
            }
            else{
                if(r==1) ans=2;
                else ans=4;
            }
        }
        else{
            if(t==pp){
                if(o1==0&&o2==0){
                    if(r==1) ans=0;
                    else ans=1;
                }
                else if(o1==0&&o2==1){
                    if(r==1) ans=1;
                    else ans=2;
                }
                else if(o1==1&&o2==0){
                    if(r==1) ans=1;
                    else ans=2;
                }
                else{
                    if(r==1) ans=2;
                    else ans=4;
                }
            }
            else{
                if(o1==0&&o2==0){
                    if(r<=2) ans=0;
                    else ans=1;
                }
                else if(o1==0&&o2==1){
                    if(r==1) ans=1;
                    else if(r==2) ans=2;
                    else ans=3;
                }
                else if(o1==1&&o2==0){
                    if(r==1) ans=1;
                    else if(r==2) ans=2;
                    else ans=3;
                }
                else{
                    if(r==1) ans=3;
                    else if(r==2) ans=7;
                    else ans=9;
                }
            }
        }
        printf("%d\n",ans);
    }
}
inline void solve2(){
    scanf("%d",&Q);
    for(int o1,o2,s,t,r;Q;--Q){
        scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
        int ans=0;
        if(s==t) ans=1;
        else if(o1+o2==0) ans=0;
        else if(o1+o2==1) ans=1;
        else ans=Dist(s,t)+1;
        printf("%d\n",ans);
    }
}
inline void solve3(){
    scanf("%d",&Q);
    for(int o1,o2,s,t,r;Q;--Q){
        scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
        int ans=0;
        if(s==t) ans=1;
        else{
            if(s==fa[t]){
                if(s==1){
                    if(h[t]==o[1][0]) ans=1;
                    else ans=0;
                }
                else{
                    int hh=(o[1].size()==1?dep[s]:dep[s]+(o[1][0]==h[s]?o[1][1]:o[1][0]));
                    if(h[t]==o[s][0]&&h[t]>hh) ans=1;
                    else ans=0;
                }
            }
            else if(t==fa[s]){
                if(siz[s]==1){
                    ans=1;
                }
                else if(t==1){
                    int hh=(o[1].size()==1?dep[s]:dep[s]+(o[1][0]==h[s]?o[1][1]:o[1][0]));
                    if(hh>o[s][0]) ans=1;
                    else ans=0;
                }
                else{
                    int hh=(o[1].size()==1?dep[s]:dep[s]+(o[1][0]==h[s]?o[1][1]:o[1][0]));
                    if(hh>o[s][0]) ans=1;
                    else ans=0;
                }
            }
            else ans=0;
        }
        printf("%d\n",ans);
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&O);
    scanf("%d",&n);
    for(int i=1,u,v;i<n;++i){
        scanf("%d%d",&u,&v);
        add(u,v);add(v,u);
    }
    dfs(1,0);dfs1(1);
    if(O==1){
        solve1();
        return 0;
    }
    if(O==2){
        solve2();
        return 0;
    }
    if(O==3||O==4){
        solve3();
        return 0;
    }
    scanf("%d",&Q);
    for(int o1,o2,s,t,r;Q;--Q){
        scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);

    }
    return 0;
}
/*
一定要在12：53发题目更正条吗......
我用样例二的结构推半天以为是只有儿子才对父亲有贡献，结果......
那很无奈了
不如去玩原神
12:20 笑点解析：本选手即将因为延时15min而导致有可能赶不上15:05的高铁
I probably won't catch the train because of the time-dalay.
hhh
*/
