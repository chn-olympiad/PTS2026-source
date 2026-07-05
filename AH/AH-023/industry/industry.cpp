#include <bits/stdc++.h>
using namespace std;
int read(){
    int xx=0,ff=1;
    char ch=getchar();
    while(ch<'0' || ch>'9'){
        if(ch=='-') ff=-1;
        ch=getchar();
    }
    while(ch>='0' && ch<='9'){
        xx=xx*10+(ch-'0');
        ch=getchar();
    }
    return xx*ff;
}
void write(long long xx){
    if(xx<0){
        putchar('-');
        xx=-xx;
    }
    if(xx>=10) write(xx/10);
    putchar(xx%10+'0');
}
inline void print(long long xx){
    write(xx);
    putchar('\n');
}
const int N=1e5;
int cc,w,n,m,fa[N+5],ez[N+5],son[N+5],dfn[N+5],ttt=0,ot[N+5],mil=0,dep[N+5],sz[N+5],tp[N+5];
vector<int> G[N+5];
void dfs1(int u,int ff){
    fa[u]=ff; dep[u]=dep[ff]+1; sz[u]=1;
    for(auto v:G[u]){
        if(v==ff) continue;
        dfs1(v,u);
        ++ez[u];
        sz[u]+=sz[v];
        if(sz[v]>sz[son[u]]) son[u]=v;
    }
}
void dfs2(int u){
    dfn[u]=++ttt;
    if(son[fa[u]]==u) tp[u]=tp[fa[u]];
    else tp[u]=u;
    if(son[u]){
        dfs2(son[u]);
        for(auto v:G[u]){
            if(v==fa[u] || v==son[u]) continue;
            dfs2(v);
        }
    }
    ot[u]=++mil;
}
bool pd(int x,int y){
    return (dfn[x]<=dfn[y] && ot[x]>=ot[y]);
}
int lca(int x,int y){
    while(tp[x]!=tp[y]){
        if(dep[tp[x]]<dep[tp[y]]) swap(x,y);
        x=fa[tp[x]];
    }
    return (dep[x]<dep[y]?x:y);
}
int dis(int x,int y){
    return dep[x]+dep[y]-2*dep[lca(x,y)];
}
int cd[N+5];
int cnt,xd[N+5],xs[N+5];
vector<int> h[N+5];
int cmp(int x,int y){ // 0: =   1: <    2: >
    int len=min(h[x].size(),h[y].size());
    for(int i=0;i<len;++i){
        int k=cmp(h[x][i],h[y][i]);
        if(k!=0) return k;
    }
    if(h[x].size()<h[y].size()) return 1;
    else if(h[x].size()>h[y].size()) return 2;
    else return 0;
}
bool gt(int x,int y){ // >
    return (cmp(x,y)==2);
}
int que(int rt,int x){
    int xt=0; cnt=0;
    auto dfs=[&](auto &dfs,int u,int ff) -> void {
        xd[u]=++xt; cd[xt]=u;
        xs[u]=1;
        if(u!=rt && ((int)(G[u].size()))==1){
            h[u]={};
            return;
        }
        for(auto v:G[u]){
            if(v==ff) continue;
            dfs(dfs,v,u);
            xs[u]+=xs[v];
        }
        for(int i=xd[u]+1;i<=xd[u]+xs[u]-1;++i) h[u].push_back(cd[i]);
        sort(h[u].begin(),h[u].end(),gt);
    };
    dfs(dfs,rt,0);
    int res=1;
    for(int i=1;i<=n;++i){
        if(gt(i,x)) ++res;
    }
    for(int i=1;i<=n;++i){
        h[i].clear();
        h[i].shrink_to_fit();
    }
    return res;
}
void solve(){
    int s=read(); int t=read(); int ox=read(); int oy=read(); int d=read();
    if(s==t){
        print(1);
        return;
    }
    int x=dis(s,t)+1;
    if(d==n){
        if(ox==1 && oy==1) print(1ll*x*x);
        else if(ox==0 && oy==0) print(1);
        else print(x);
        return;
    }
    if(d==1){
        if(ox==1 && oy==1) print(x);
        else if(ox==0 && oy==0) print(s==t);
        else print(1);
        return;
    }
    if(cc==1){
        if(s!=w && t!=w){
            if(ox==1 && oy==1) print(3+2*(1+(d>=2)+(d>=3)));
            else if(ox==0 && oy==0) print((d>=3));
            else print(1+(d>=2)+(d>=3));
        }
        else if(s==w){
            if(ox==1 && oy==1) print(1+(d>=2) + 1+(d>=2));
            else if(ox==0 && oy==0) print(1);
            else print(1+(d>=2));
        }
        else{
            if(ox==1 && oy==1) print(1+(d>=2) + 1+(d>=2));
            else if(ox==0 && oy==0) print((d>=2));
            else print(1+(d>=2));
        }
        return;
    }
    if(ox==0 && oy==0) print(que(s,t)<=d);
    else{
        vector<int> z;
        int x=lca(s,t);
        for(int i=1;i<=n;++i){
            if(pd(x,i) && (pd(i,s) || pd(i,t))) z.push_back(i);
        }
        vector<int> A,B;
        if(ox==1) A=z;
        else A={s};
        if(oy==1) B=z;
        else B={t};
        int res=0;
        for(auto i:A){
            for(auto j:B){
                res+=(que(i,j)<=d);
            }
        }
        print(res);
    }
}
int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cc=read();
    n=read();
    w=1;
    for(int i=1;i<n;++i){
        int uu=read(); int vv=read();
        G[uu].push_back(vv);
        G[vv].push_back(uu);
    }
    if(cc==1){
        for(int i=1;i<=n;++i){
            if(((int)(G[i].size()))>1) w=i;
        }
    }
    dfs1(1,0);
    dfs2(1);
    m=read();
    while(m--){
        solve();
    }
    return 0;
}