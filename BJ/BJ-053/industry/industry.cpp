#include<bits/stdc++.h>
using namespace std;
int n,m;
vector<int> e[100010];
int deg[100010];
int dep[100010],fa[100010][20];
void dfs(int u,int fat)
{
    dep[u]=dep[fat]+1,fa[u][0]=fat;
    for(int i=1; i<=19; ++i) fa[u][i]=fa[fa[u][i-1]][i-1];
    for(int v:e[u])
    {
        if(v!=fat) dfs(v,u);
    }
}
int get_lca(int u,int v)
{
    if(dep[u]<dep[v]) swap(u,v);
    int cj=dep[u]-dep[v];
    for(int i=0; i<=19; ++i)
    {
        if(cj>>i&1) u=fa[u][i];
    }
    if(u==v) return u;
    for(int i=19; i>=0; --i)
    {
        if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
    }
    return fa[u][0];
}
int ax[100010];
vector<int> ee[100010];
void get_ax(int u,int fa)
{
    ee[u].clear();
    ax[u]=0;
    for(int v:e[u])
    {
        if(v==fa) continue;
        assert(v!=u);
        ee[u].push_back(v);
        get_ax(v,u);
        ax[u]=max(ax[u],ax[v]+1);
    }
}
int cmp(int x,int y);
bool ccmp(int x,int y) { return cmp(x,y)==1; } // x>y
map<pair<int,int>,int> vis;
int cmp(int x,int y)
{
    //cout<<"cmp: "<<x<<' '<<y<<'\n';
    if(ax[x]!=ax[y]) return ax[x]>ax[y]?1:-1;
    if(vis.find({x,y})!=vis.end()) return vis[{x,y}];
    if(vis.find({y,x})!=vis.end()) return -vis[{y,x}];
    sort(ee[x].begin(),ee[x].end(),ccmp),sort(ee[y].begin(),ee[y].end(),ccmp);
    for(int i=0; i<min(ee[x].size(),ee[y].size()); ++i)
    {
        int now=cmp(ee[x][i],ee[y][i]);
        if(now!=0)
        {
            if(ax[x]!=ax[y]) assert((ax[x]>ax[y]?1:-1)==now);
            return now;
        }
    }
    return vis[{x,y}]=(ee[x].size()>ee[y].size()?1:ee[x].size()==ee[y].size()?0:-1);
}
int main()
{
    //system("diff industry12.out industry12.ans");return 0;
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int testid; cin>>testid;
    cin>>n;
    for(int i=1; i<=n-1; ++i)
    {
        int u,v; cin>>u>>v,++deg[u],++deg[v];
        e[u].push_back(v),e[v].push_back(u);
    }
    int wh=1;
    while(wh<=n && deg[wh]!=n-1) ++wh;
    if(wh<=n)
    {
        cin>>m;
        for(int i=1; i<=m; ++i)
        {
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            vector<int> lj;
            if(s==t) lj.push_back(s);
            else if(s==wh || t==wh) lj.push_back(s),lj.push_back(t);
            else lj.push_back(s),lj.push_back(wh),lj.push_back(t);
            vector<int> X,Y;
            if(ox==0) X.push_back(s); else X=lj;
            if(oy==0) Y.push_back(t); else Y=lj;
            int cnt=0;
            for(int j:X)
            {
                for(int k:Y)
                {
                    int f;
                    if(j==wh) f=(k==wh?1:2);
                    else f=(k==j?1:k==wh?2:3);
                    cnt+=(f<=r);
                }
            }
            cout<<cnt<<'\n';
        }
        return 0;
    }
    if(testid==2)
    {
        dfs(1,0);
        cin>>m;
        for(int i=1; i<=m; ++i)
        {
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            if(ox==0 && oy==0) cout<<(s==t)<<'\n';
            else if(ox!=oy) cout<<1<<'\n';
            else cout<<dep[s]+dep[t]-2*dep[get_lca(s,t)]+1<<'\n';
        }
        return 0;
    }
    if(5<=testid && testid<=8 || 1)
    {
        cin>>m;
        for(int i=1; i<=m; ++i)
        {
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            vis.clear();
            get_ax(s,0);
            int cnt=0;
            for(int j=1; j<=n; ++j) cnt+=(ax[t]<ax[j]);
            if(cnt+1>r) { cout<<0<<'\n'; continue; }
            int ccnt=cnt;
            for(int j=1; j<=n; ++j) ccnt+=(ax[t]==ax[j]);
            if(ccnt-1+1<=r) { cout<<1<<'\n'; continue; }
            for(int j=1; j<=n; ++j)
            {
                if(ax[t]==ax[j] && t!=j) cnt+=(cmp(j,t)==1);
            }
            cout<<(cnt+1<=r)<<'\n';
        }
    }
    return 0;
}
