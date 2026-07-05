#include <bits/stdc++.h>

using namespace std;

const int N = 2e5+50;
int n,m,head[N],cnt,dfn[N],st[N][20],idx,lg[N],depth[N],d[N],root;
struct E{
    int next,to;
}e[N<<1];
inline void add(int x,int y){e[++cnt]=(E){head[x],y};head[x]=cnt;}
inline void dfs(int now,int father)
{
    dfn[now]=++idx;
    st[idx][0]=father;
    for(int i=head[now];i;i=e[i].next)
    {
        if(e[i].to==father)continue;
        depth[e[i].to]=depth[now]+1;
        dfs(e[i].to,now);
    }
}
inline bool cmp(int x,int y){return depth[x]<depth[y];}
inline void init(){for(int j=1;j<=18;j++)for(int i=1;i+(1<<j)-1<=n;i++)st[i][j]=min(st[i][j-1],st[i+(1<<j-1)][j-1],cmp);}
inline int LCA(int x,int y)
{
    if(x==y)return x;
    x=dfn[x];y=dfn[y];
    if(x>y)swap(x,y);
    x++;
    return min(st[x][lg[y-x+1]],st[y-(1<<lg[y-x+1])+1][lg[y-x+1]],cmp);
}
inline int dist(int x,int y){return depth[x]+depth[y]-2*depth[LCA(x,y)];}
inline void solve1()
{
    while(m--)
    {
        int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
        if(s==t)
        {
            cout<<1<<'\n';
            continue;
        }
        vector <int> S,T;
        if(ox==0)S.push_back(s);
        else
        {
            if(d[s]==d[t])S.push_back(s),S.push_back(root),S.push_back(t);
            else S.push_back(s),S.push_back(t);
        }
        if(oy==0)T.push_back(t);
        else
        {
            if(d[s]==d[t])T.push_back(s),T.push_back(root),T.push_back(t);
            else T.push_back(s),T.push_back(t);
        }
        int ans=0;
        for(auto v:S)
        {
            for(auto u:T)
            {
                if(dist(u,v)+1<=r)ans++;
            }
        }
        cout<<ans<<'\n';
    }
}
inline void solve2()
{
    while(m--)
    {
        int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
        if(ox)
        {
            if(oy)cout<<dist(s,t)+1<<'\n';
            else cout<<1<<'\n';
        }
        else
        {
            if(oy)cout<<1<<'\n';
            else cout<<(s==t)<<'\n';
        }
    }
}

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    lg[0]=-1;
    for(int i=1;i<N;i++)lg[i]=lg[i>>1]+1;
    int c;cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;cin>>u>>v;
        add(u,v);add(v,u);
        d[u]++;d[v]++;
    }
    root=1;
    for(int i=1;i<=n;i++){if(d[i]>d[root])root=i;}
    dfs(root,0);
    init();
    cin>>m;
    if(c==1)solve1();
    else if(c==2)solve2();
    return 0;
}