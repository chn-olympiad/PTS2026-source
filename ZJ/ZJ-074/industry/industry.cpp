#include<bits/stdc++.h>
#define rg register
#define ll long long
using namespace std;
namespace yl
{
    mt19937 gen(random_device{}());
    const int N=1e5;

    int c,n,m;


    bool vis1[N+5];int rt1;
    inline void solve1()
    {
        for(rg int i=1,u,v;i<n;++i)
        {
            cin>>u>>v;
            if(vis1[u]) rt1=u;
            if(vis1[v]) rt1=v;
            vis1[u]=true,vis1[v]=true;
        }
        cin>>m;
        for(rg int i=1,s,t,o1,o2,r;i<=m;++i)
        {
            cin>>s>>t>>o1>>o2>>r;
            if(s==t) cout<<"1\n";
            else if(o1&&o2)
            {
                if(s==rt1||t==rt1) cout<<(r==1?2:4)<<'\n';
                else cout<<(r==1?3:(r==2?7:9))<<'\n';
            }else if(o1||o2)
            {
                if(s==rt1||t==rt1) cout<<(r==1?1:2)<<'\n';
                else cout<<min(r,3)<<'\n';
            }else
            {
                if(s==rt1||t==rt1) cout<<(r>1)<<'\n';
                else cout<<(r>2)<<'\n';
            }
        }
    }


    struct edge{int to,nxt;}e[(N<<1)+5];int head[N+5],cnt;
    inline void add(const int u,const int v){e[++cnt]={v,head[u]},head[u]=cnt;}

    int fa[N+5],dep[N+5],siz[N+5],son[N+5],top[N+5];
    void dfs1(const int u)
    {
        dep[u]=dep[fa[u]]+1,siz[u]=1;
        for(rg int i=head[u],v;i;i=e[i].nxt)
        {
            v=e[i].to;if(v==fa[u]) continue;
            fa[v]=u,dfs1(v),siz[u]+=siz[v];
            if(siz[v]>siz[son[u]]) son[u]=v;
        }
    }
    void dfs2(const int u)
    {
        if(!son[u]) return ;
        top[son[u]]=top[u],dfs2(son[u]);
        for(rg int i=head[u],v;i;i=e[i].nxt)
        {
            v=e[i].to;if(v==fa[u]||v==son[u]) continue;
            top[v]=v,dfs2(v);
        }
    }
    
    inline int LCA(int x,int y)
    {
        while(top[x]^top[y])
        {
            if(dep[top[x]]<dep[top[y]]) swap(x,y);
            x=fa[top[x]];
        }return dep[x]<dep[y]?x:y;
    }
    inline int dis(const int x,const int y){return dep[x]+dep[y]-(dep[LCA(x,y)]<<1)+1;}

    inline void solve2()
    {
        for(rg int i=1,u,v;i<n;++i)
            cin>>u>>v,add(u,v),add(v,u);
        dfs1(1),dfs2(top[1]=1);
        cin>>m;
        for(rg int i=1,s,t,o1,o2,r;i<=m;++i)
        {
            cin>>s>>t>>o1>>o2>>r;
            if(o1&&o2) cout<<dis(s,t)<<'\n';
            else if(o1||o2) cout<<"1\n";
            else cout<<"0\n";
        }
    }

    vector<int>b[N+5];
    void dfs(const int u)
    {
        b[u].clear();
        int tmmp=0;for(rg int i=head[u];i;i=e[i].nxt) if(e[i].to^fa[u]) ++tmmp;
        if(!tmmp) return b[u].push_back(1),void();
        b[u].push_back(0);
        for(rg int i=head[u],v;i;i=e[i].nxt)
        {
            v=e[i].to;if(v==fa[u]) continue;
            fa[v]=u,dfs(v);
            for(rg int j=0;j<b[v].size();++j)
                if(j+1>=b[u].size()) b[u].push_back(b[v][j]);
                else b[u][j+1]+=b[v][j];
        }
    }

    int num[N+5],pos[N+5],p[N+5],tmp[N+5],ans[N+5],rk[N+5];

    struct QUERY{int t,r,id;};
    vector<QUERY>qry[N+5];

    inline void solve()
    {
        cin>>c>>n;
        
        if(c==1) return solve1();
        if(c==2) return solve2();

        for(rg int i=1,u,v;i<n;++i)
            cin>>u>>v,add(u,v),add(v,u);
        cin>>m;
        for(rg int i=1,s,t,o1,o2,r;i<=m;++i)
            cin>>s>>t>>o1>>o2>>r,qry[s].push_back({t,r,i});
        for(rg int i=1;i<=n;++i)
        {
            if(!qry[i].size()) continue;
            fa[i]=0,dfs(i);
            for(rg int j=1;j<=n;++j) p[j]=j;
            for(rg int j=0;j<b[i].size();++j)
            {
                int v=0;
                for(rg int l=1;l<=n;++l)
                    if(j>=b[l].size()) ++num[0];
                    else ++num[b[l][j]+1],v=max(v,b[l][j]+1);
                pos[v]=1;for(rg int i=v-1;~i;--i) pos[i]=pos[i+1]+num[i+1];
                for(rg int l=1;l<=n;++l) tmp[pos[j>=b[p[l]].size()?0:b[p[l]][j]+1]++]=p[l];
                for(rg int l=1;l<=n;++l) p[l]=tmp[l];
                while(~v) num[v--]=0;
            }
            rk[p[1]]=1;
            for(rg int j=2;j<=n;++j)
                if(b[p[j]].size()^b[p[j-1]].size()) rk[p[j]]=rk[p[j-1]]+1;
                else
                {
                    bool flag=true;
                    for(rg int l=0;l<b[p[j]].size();++l)
                        if(b[p[j]][l]^b[p[j-1]][l]) flag=false;
                    if(flag) rk[p[j]]=rk[p[j-1]];
                    else rk[p[j]]=rk[p[j-1]]+1;
                }
            for(rg int j=0;j<qry[i].size();++j)
                ans[qry[i][j].id]=rk[qry[i][j].t]<=qry[i][j].r;
        }

        for(rg int i=1;i<=m;++i)
            cout<<ans[i]<<'\n';
    }
}

signed main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    return yl::solve(),0;
}