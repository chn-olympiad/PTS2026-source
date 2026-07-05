#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e5+5,M=22,L=2005;
int C,n,Q,fa[N][M],dep[N],rt,com[L][L];
vector<int> e[N],e2[N];
vector<pair<int,int> > del;
void insert(int u,int v){e[u].emplace_back(v);e[v].emplace_back(u);}
void dfs(int x,int Fa)
{
    fa[x][0]=Fa;
    for(int i=1;i<=20;i++) fa[x][i]=fa[fa[x][i-1]][i-1];
    for(auto y:e[x])
        if(y!=Fa) dep[y]=dep[x]+1,dfs(y,x);
}
int compare(int x,int y)
{
    if(com[x][y]!=-2) return com[x][y];
    if(com[y][x]!=-2) return -com[y][x];
    del.emplace_back(x,y);
    int p=e2[x].size(),q=e2[y].size();
    for(int i=0;i<min(p,q);i++)
    {
        int d=compare(e2[x][i],e2[y][i]);
        if(d==-1) return com[x][y]=-1;
        if(d==1) return com[x][y]=1;
    }
    if(p<q) return com[x][y]=-1;
    if(p>q) return com[x][y]=1;
    return com[x][y]=0;
}
void dfs2(int x,int Fa)
{
    for(auto y:e[x])
        if(y!=Fa) e2[x].emplace_back(y),dfs2(y,x);
}
void dfs3(int x)
{
    for(auto y:e2[x]) dfs3(y);
    sort(e2[x].begin(),e2[x].end(),[](int x,int y){return compare(x,y)==1;});
}
int LCA(int u,int v)
{
    if(dep[u]<dep[v]) swap(u,v);
    for(int i=20;i>=0;i--)
        if(dep[fa[u][i]]>=dep[v]) u=fa[u][i];
    if(u==v) return u;
    for(int i=20;i>=0;i--)
        if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
    return fa[u][0];
}
int func(int x,int y)
{
    if(x==rt)
    {
        if(y==rt) return 1;
        return 2;
    }
    if(y==x) return 1;
    if(y==rt) return 2;
    return 3;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&C,&n);
    for(int i=1,u,v;i<n;i++) scanf("%d%d",&u,&v),insert(u,v);
    scanf("%d",&Q);
    if(C==2)
    {
        dep[1]=1;dfs(1,0);
        for(int s,t,ox,oy,r;Q--;)
        {
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox&&oy)
            {
                int lca=LCA(s,t);
                printf("%d\n",dep[s]+dep[t]-dep[lca]*2+1);
            }
            else if(!ox&&!oy) printf("%d\n",s==t);
            else printf("1\n");
        }
    }
    else if(C==1)
    {
        for(int i=1;i<=n;i++)
            if(e[i].size()==n-1) rt=i;
        for(int s,t,ox,oy,r;Q--;)
        {
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            vector<int> p,q;
            if(ox)
            {
                if(s==t) p.emplace_back(s);
                else if(s==rt||t==rt) p.emplace_back(s),p.emplace_back(t);
                else p.emplace_back(s),p.emplace_back(t),p.emplace_back(rt);
            }
            else p.emplace_back(s);
            if(oy)
            {
                if(s==t) q.emplace_back(s);
                else if(s==rt||t==rt) q.emplace_back(s),q.emplace_back(t);
                else q.emplace_back(s),q.emplace_back(t),q.emplace_back(rt);
            }
            else q.emplace_back(t);
            int res=0;
            for(auto x:p)
                for(auto y:q)
                    res+=func(x,y)<=r;
            printf("%d\n",res);
        }
    }
    else
    {
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++) com[i][j]=-2;
        for(int s,t,ox,oy,r;Q--;)
        {
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            dfs2(s,0);dfs3(s);
            int num=1;
            for(int i=1;i<=n;i++)
                if(i!=t) num+=compare(t,i)==-1;
            printf("%d\n",num<=r);
            for(auto pr:del) com[pr.first][pr.second]=-2;
            del.clear();
            for(int i=1;i<=n;i++) e2[i].clear();
        }
    }
    return 0;
}