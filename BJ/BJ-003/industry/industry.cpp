/*
听天由命。
*/
#include<bits/stdc++.h>
using namespace std;
namespace Mortis{
vector<int>edge[100001];
int dep[100001],f[20][100001];
void dfs(int u,int fa){
    f[0][u]=fa;
    for(const auto&v:edge[u])
        if(v!=fa)
            dep[v]=dep[u]+1,dfs(v,u);
}
int lca(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    for(int i=20;i--;)
        if((dep[u]-dep[v])&(1<<i))
            u=f[i][u];
    if(u==v)return u;
    for(int i=20;i--;)
        if(f[i][u]!=f[i][v])
            u=f[i][u],v=f[i][v];
    return f[0][u];
}
int c,n,m,s,t,ox,oy,r;
int fa[200001];
void dfs1(int u){
    for(const auto&v:edge[u])
        if(v!=fa[u])
            fa[v]=u,dfs1(v);
}
pair<int,int>edges[200001];
vector<int>e1[200001],e2[200001];
int getid(int u,int v){
    if(fa[u]==v)return u*2-1;
    return v*2;
}
int deg[200001];
int rk[200001];
int cmp(int u,int v){
    for(int i=0;i<e1[u].size()&&i<e1[v].size();++i)
        if(rk[e1[u][i]]!=rk[e1[v][i]])
            return rk[e1[u][i]]<rk[e1[v][i]]?1:-1;
    if(e1[u].size()==e1[v].size())return 0;
    return e1[u].size()>e1[v].size()?1:-1;
}
int q[200001],fr,tl;
int dfs2(int u,int fa,int x){
    int c=(rk[getid(fa,u)]<x);
    for(const auto&v:edge[u])if(v!=fa)c+=dfs2(v,u,x);
    return c;
}
int dfs3(int u,int fa,int to){
    if(u==to)return getid(fa,u);
    int _;
    for(const auto&v:edge[u])if(v!=fa){
        _=dfs3(v,u,to);
        if(_>0)return _;
    }return 0;
}
void solve(){
    dfs1(1);
    for(int u=2;u<=n;++u)
        edges[u*2-1]=make_pair(u,fa[u]),edges[u*2]=make_pair(fa[u],u);
    fr=tl=0;vector<int>cand;
    for(int i=3;i<=2*n;++i){
        auto [v,u]=edges[i];
        for(const auto&vv:edge[u])
            if(vv!=v)
                e1[i].push_back(getid(u,vv)),e2[getid(u,vv)].push_back(i),++deg[i];
        if(!deg[i])q[tl++]=i,rk[i]=0,cand={i};
        else rk[i]=-1;
    }
    for(;fr<tl;){
        int u=q[fr++];
        for(const auto&v:e2[u]){
            if(--deg[v])continue;
            int l=0,r=cand.size();
            sort(e1[v].begin(),e1[v].end(),[](const auto&x,const auto&y){return rk[x]<rk[y];});
            int i=0,t;
            for(i=0;i<cand.size();++i)
                if((t=cmp(v,cand[i]))>=0)
                    break;
            if(t==0)rk[v]=i;
            else{
                for(int j=0;j<tl;++j)
                    if(rk[q[j]]>=i)
                        ++rk[q[j]];
                rk[v]=i,cand.insert(cand.begin()+i,v);
            }
            /*
            for(;l<r;){
                int mid=l+r>>1,x=cand[mid];
                int t=cmp(v,x);
                if(t==0){rk[v]=mid;break;}
                if(t==1)r=mid;
                else l=mid+1;
            }
            if(rk[v]<0){
                if(l==cand.size())rk[v]=cand.size(),cand.push_back(v);
                else{
                    int t=cmp(v,l);
                    if(t==0)rk[v]=l;
                    else{
                        assert(t>0);
                        for(int i=0;i<tl;++i)
                            if(rk[q[i]]>=l)
                                ++rk[q[i]];
                        rk[v]=l;
                        cand.insert(cand.begin()+l,v);
                    }
                }
            }
            */
            q[tl++]=v;
        }
    }
    for(scanf("%d",&m);m--;){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(s==t)puts("1");
        int c=2,id=dfs3(s,0,t);
        for(const auto&u:edge[s])
            c+=dfs2(u,s,rk[id]);
        printf("%d\n",c<=r);
    }
}
void main(){
    scanf("%d%d",&c,&n);
    for(int u,v,i=1;i<n;++i)
        scanf("%d%d",&u,&v),edge[u].push_back(v),edge[v].push_back(u);
    if(c==1){
        int root=1;
        for(;edge[root].size()<n-1;++root);
        auto calc=[&root](int u,int v){
            if(v==u)return 1;
            if(u==root)return 2;
            if(v==root)return 2;
            return 3;
        };
        for(scanf("%d",&m);m--;){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            vector<int>cand;
            if(s==t)cand={s};
            else if(s==root||t==root)cand={s,t};
            else cand={s,t,root};
            vector<int>X,Y;
            if(ox)X=cand;
            else X={s};
            if(oy)Y=cand;
            else Y={t};
            int cnt=0;
            for(const auto&x:X)
                for(const auto&y:Y)
                    cnt+=(calc(x,y)<=r);
            printf("%d\n",cnt);
        }
    }else if(c==2){
        dfs(1,0);
        for(int i=1;i<20;++i)
            for(int j=1;j<=n;++j)
                f[i][j]=f[i-1][f[i-1][j]];
        for(scanf("%d",&m);m--;){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(!ox&&!oy)printf("%d\n",s==t);
            else if(ox&&oy)printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
            else puts("1");
        }
    }else solve();
}
}
int main(){
    freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
    Mortis::main();
    return 0;
}