#include<bits/stdc++.h>
using namespace std;
int read(){
    int p=0;char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9') p=(p<<1)+(p<<3)+ch-'0',ch=getchar();
    return p;
}
const int N=1e5+5;
int cid,n,m,d[N];
vector<int> e[N];
namespace solve1{
    int id,fa[N],z;
    int get(int x,int y){
        int num=0;
        if(x==id){
            if(y==id) num=1;
            else num=2;
        }
        else{
            if(y==x) num=1;
            else if(y==id) num=2;
            else num=3;
        }
        if(z>=num) return 1;
        else return 0;
    }
    void solve(){ 
        for(int i=1;i<=n;i++) if(d[i]==n-1) id=i; 
        for(int i=1;i<=n;i++) if(id==i) fa[i]=0;else fa[i]=id;
        while(m--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            z=r;
            if(s==t){
                printf("%d\n",get(s,t));
                continue;
            }
            int sum=0;
            if(ox==1){
                if(oy==1){
                    sum+=get(s,s);
                    sum+=get(s,t);
                    sum+=get(t,s);
                    sum+=get(t,t);
                    if(s!=id&&t!=id){
                        sum+=get(s,id);
                        sum+=get(t,id);
                        sum+=get(id,s);
                        sum+=get(id,id);
                        sum+=get(id,t);
                    }
                }
                else{
                    sum+=get(s,t);
                    sum+=get(t,t);
                    if(s!=id&&t!=id) sum+=get(id,t);
                }
            }
            else{
                if(oy==1){
                    sum+=get(s,s);
                    sum+=get(s,t);
                    if(s!=id&&t!=id) sum+=get(s,id);
                }
                else{
                    sum=get(s,t);
                }
            }
            printf("%d\n",sum);
        }
    }
}
namespace solve2{
    int dep[N];
    int sz[N],son[N],fa[N],top[N];
    void dfs(int u,int f){
        dep[u]=dep[f]+1;
        sz[u]=1;fa[u]=f;
        for(int v:e[u]){
            if(v==f) continue;
            dfs(v,u);
            sz[u]+=sz[v];
            if(sz[son[u]]<sz[v]) son[u]=v;
        }
    }
    void dfs1(int u,int t){
        top[u]=t;
        if(!son[u]) return;
        dfs1(son[u],t);
        for(int v:e[u]){
            if(v==fa[u]||v==son[u]) continue;
            dfs1(v,v);
        }
    }
    int lca(int x,int y){
        while(top[x]!=top[y]){
            if(dep[top[x]]<dep[top[y]]) swap(x,y);
            x=fa[top[x]];
        }
        return dep[x]<dep[y]?x:y;
    }
    int dis(int x,int y){
        int lc=lca(x,y);
        return dep[x]+dep[y]-2*dep[lc]+1;
    }
    void solve(){
        dfs(1,0);
        dfs1(1,1);
        while(m--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(ox==oy&&ox==0){
                if(s==t) puts("1");
                else puts("0");
            }
            else if(ox==oy&&ox==1){
                printf("%d\n",dis(s,t));
            }
            else printf("1\n");
        }
    }
}
namespace solve3{ 
    void solve(){ 
        while(m--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            bool flag=1;
            for(int o:e[s]){
                if(o==t) flag=0;
            }
            if(flag){
                puts("0");
                continue;
            }
            puts("1");
        }
    }
}
namespace baoli{
    vector<int> g[N];
    int fa[N];
    void dfs(int u,int f){
        fa[u]=f;
        for(int v:e[u]){
            if(v==f) continue;
            dfs(v,u);
            g[u].push_back(v);
        }
    }
    bool deng;
    bool cmp(int x,int y){
        deng=0;
        int p=g[x].size(),q=g[y].size();
        int len=min(p,q);
        if(len==0){
            if(g[x].size()==g[y].size()) deng=1;
            return g[x].size()>g[y].size();
        }
        for(int i=0;i<len;i++){
            bool flag=cmp(g[x][i],g[y][i]);
            if(flag) return 1;
            if(!deng) return 0;
            deng=0;
        }
        if(p==q){
            deng=1;
            return 0;
        }
        return p>q;
    }
    void dfs1(int u){
        for(int v:g[u]) dfs1(v);
        sort(g[u].begin(),g[u].end(),cmp);
    }
    void solve(){
        while(m--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            for(int i=1;i<=n;i++) g[i].clear();
            dfs(s,0);
            dfs1(s);
            int cnt=1;
            for(int i=1;i<=n;i++){
                if(cmp(i,t)) cnt++;
            } 
            if(cnt<=r) puts("1");
            else puts("0");
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cid=read();n=read();
    for(int i=1;i<n;i++){
        int x=read(),y=read();
        e[x].push_back(y);
        e[y].push_back(x);
        d[x]++;d[y]++;
    }
    m=read();
    if(cid==1){
        solve1::solve();
        return 0;
    }
    if(cid==2){
        solve2::solve();
        return 0;
    }
    if(cid>=3&&cid<=4){
        solve3::solve();
        return 0;
    }
    if(cid<=8){
        baoli::solve();
        return 0;
    }
    return 0;
}