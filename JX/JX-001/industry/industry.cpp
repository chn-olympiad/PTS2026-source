#include<bits/stdc++.h>
using namespace std;
struct FSI{
    template<typename T>
    FSI& operator >> (T&res){
        res=0;T f=1;char ch=getchar();
        while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
        while(isdigit(ch)){res=(res*10)+(ch-48);ch=getchar();}
        res*=f;
        return *this;
    }
} scan;
namespace specialA{
    const int N=1e5+5;
    int n;
    int center,d[N];
    int rnk(int x,int y){
        if(x==center){
            return y==center?1:2;
        } else {
            if(y==x) return 1;
            else if(y==center) return 2;
            else return 3;
        }
    }
    void work(){
        scan>>n;
        for(int i=1,u,v;i<n;i++){
            scan>>u>>v;
            d[u]++,d[v]++;
        }
        for(int i=1;i<=n;i++) if(d[i]!=1) center=i;
        int m;
        scan>>m;
        int s,t,ox,oy,r;
        for(int i=1;i<=m;i++){
            scan>>s>>t>>ox>>oy>>r;
            vector<int> S,T;
            if(ox==0) S.emplace_back(s);
            else {
                if(s!=center) S.emplace_back(s);
                if(t!=center) S.emplace_back(t);
                S.emplace_back(center);
            }
            if(oy==0) T.emplace_back(t);
            else {
                if(s!=center) T.emplace_back(s);
                if(t!=center) T.emplace_back(t);
                T.emplace_back(center);
            }
            int res=0;
            for(int x:S){
                for(int y:T){
                    if(rnk(x,y)<=r) res++;
                }
            }
            printf("%d\n",res);
        }
    }
}
const int N=1e5+5;
vector<int> G[N];
namespace shupou{
    int dep[N],fa[N],top[N],sz[N],son[N],dfn[N],rnk[N],timestamp;
    void dfs(int u,int f){
        fa[u]=f,dep[u]=dep[f]+1,sz[u]=1;
        for(int v:G[u]){
            if(v!=f){
                dfs(v,u),sz[u]+=sz[v];
                if(sz[v]>sz[son[u]]) son[u]=v;
            }
        }
    }
    void xfs(int u,int tt){
        dfn[u]=++timestamp;
        top[u]=tt;
        if(son[u]) xfs(son[u],tt);
        for(int v:G[u]){
            if(v!=fa[u]&&v!=son[u]) xfs(v,v);
        }
    }
    int lca(int u,int v){
        while(top[u]!=top[v]){
            if(dep[top[u]]>dep[top[v]]) u=fa[top[u]];
            else v=fa[top[v]];
        }
        return dep[u]<dep[v]?u:v;
    }
    int getcnt(int u,int v){
        return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
    }
}
namespace r_equal_1{
    void work(){
        using shupou::getcnt;
        int n;
        scan>>n;
        for(int i=1,u,v;i<n;i++){
            scan>>u>>v;
            G[u].emplace_back(v),G[v].emplace_back(u);
        }
        shupou::dfs(1,0),shupou::xfs(1,1);
        int m;
        scan>>m;
        int s,t,ox,oy,r;
        for(int i=1;i<=m;i++){
            scan>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0) printf("%d\n",s==t);
            else if(ox+oy==1) printf("%d\n",1);
            else printf("%d\n",getcnt(s,t));
        }
    }  
}
string str[2005];
int rnk[2005];
void dfs(int u,int f){
    str[u]='(';
    for(int v:G[u]){
        if(v==f) continue;
        dfs(v,u);
    }
    sort(G[u].begin(),G[u].end(),[](const int &x,const int &y){
        return str[x]<str[y];
    });
    for(int v:G[u]){
        if(v!=f) str[u]+=str[v];
    }
    str[u]+=')';
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    scan>>c;
    if(c==1){
        specialA::work();
        return 0;
    }
    if(c==2){
        r_equal_1::work();
        return 0;
    }
    int n;
    scan>>n;
    for(int i=1,u,v;i<n;i++){
        scan>>u>>v;
        G[u].emplace_back(v),G[v].emplace_back(u);
    }
    int m;
    scan>>m;
    int s,t,ox,oy,r;
    for(int i=1;i<=m;i++){
        scan>>s>>t>>ox>>oy>>r;
        dfs(s,0);
        int cnt=1;
        for(int j=1;j<=n;j++) if(str[j]<str[t]) cnt++;
        printf("%d\n",cnt<=r);
    }
    return 0;
}