#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m,u[N],v[N],FA[N][21],d[N],root,deg[N],id[N],cnt,ans[N],nm[N],siz[N];
vector<int>edge[N],e[N],f[N];
bool vis[N];
struct node{    
    int id,y,r;
};
vector<node>vec[N];
void dfs(int x,int fa)
{
    d[x]=d[fa]+1;
    FA[x][0]=fa;
    for(int i=0;i<edge[x].size();i++)
    {
        int to=edge[x][i];
        if(to==fa)
        continue;
        dfs(to,x);
    }
    return;
}
int LCA(int x,int y)
{
    if(d[x]<d[y])
    swap(x,y);
    while(d[x]!=d[y])
    {
        int k=log2(d[x]-d[y]);
        x=FA[x][k];
    }
    if(x==y)
    return x;
    for(int i=20;i>=0;i--)
    {
        if(FA[x][i]!=FA[y][i])
        x=FA[x][i],y=FA[y][i];
    }
    return FA[x][0];
}
void pre()
{
    dfs(1,0);
    for(int i=1;i<=20;i++)
    {
        for(int j=1;j<=n;j++)
        {
            FA[j][i]=FA[FA[j][i-1]][i-1];
        }
    }
    return;
}
vector<int> get(int x,int y)
{
    int l=LCA(x,y);
    vector<int>vec;
    while(x!=l)
    {
        vec.push_back(x);
        x=FA[x][0];
    }
    while(y!=l)
    {
        vec.push_back(y);
        y=FA[y][0];
    }
    vec.push_back(l);
    return vec;
}
int culc(int x,int y)
{
    if(x==root)
    {
        if(y==x)
        return 1;
        else
        return 2;
    }
    else
    {
        if(y==x)
        return 1;
        else if(y==root)
        return 2;
        else
        return 3;
    }
}
void solve()
{
    for(int i=1;i<n;i++)
    {
        deg[u[i]]++;
        deg[v[i]]++;
    }
    for(int i=1;i<=n;i++)
    {
        if(deg[i]==n-1)
        {
            root=i;
            break;
        }
    }
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vector<int>x,y;
        if(ox==0)
        x.push_back(s);
        else
        x=get(s,t);
        if(oy==0)
        y.push_back(t);
        else
        y=get(s,t);
        int ans=0;
        for(int i=0;i<x.size();i++)
        {
            for(int j=0;j<y.size();j++)
            {
                ans+=(culc(x[i],y[i])<=r);
            }
        }
        cout<<ans<<'\n';
    }
    return;
}
void solve2()
{
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(s==t)
        cout<<1<<'\n';
        else if(ox==0&&oy==0)
        {
            cout<<0<<'\n';
        }
        else if(ox==1&&oy==1)
        {
            cout<<get(s,t).size()<<'\n';
        }
        else
        {
            cout<<1<<'\n';
        }
    }
    return;
}
void dfs2(int x,int fa)
{
    for(int i=0;i<edge[x].size();i++)
    {
        int to=edge[x][i];
        if(to==fa)
        continue;
        dfs2(to,x);
        e[x].push_back(to);
        f[to].push_back(x);
        deg[x]++;
    }
    return;
}
struct pd{
    int id;
    vector<int>vec;
};
bool cmp(pd x,pd y)
{
    int us=min(x.vec.size(),y.vec.size());
    for(int i=0;i<us;i++)
    {
        if(x.vec[i]<y.vec[i])
        return 1;
        else if(x.vec[i]>y.vec[i])
        return 0;
    }
    if(x.vec.size()<y.vec.size())
    return 1;
    else
    return 0;
}
void dfs3(int x,int fa)
{
    siz[x]=1;
    for(int i=0;i<edge[x].size();i++)
    {
        int to=edge[x][i];
        if(to==fa)
        continue;
        dfs3(to,x);
        siz[x]+=siz[to];
    }
    return;
}
void dfs4(int x,int fa)
{
    int mx=0;
    for(int i=0;i<edge[x].size();i++)
    {
        int to=edge[x][i];
        if(to==fa)
        continue;
        mx=max(mx,siz[to]);
    }
    for(int i=0;i<edge[x].size();i++)
    {
        int to=edge[x][i];
        if(siz[to]==mx)
        vis[to]=1;
    }
    for(int i=0;i<vec[x].size();i++)
    {
        if(vec[x][i].y==x||vis[vec[x][i].y]==1)
        ans[vec[x][i].id]=1;
    }
    for(int i=0;i<edge[x].size();i++)
    {
        int to=edge[x][i];
        if(siz[to]==mx)
        vis[to]=0;
    }
    for(int i=0;i<edge[x].size();i++)
    {
        int to=edge[x][i];
        if(to==fa)
        continue;
        siz[x]-=siz[to];
        siz[to]+=siz[x];
        dfs4(to,x);
        siz[to]-=siz[x];
        siz[x]+=siz[to];
    }
    return;
}
void solve4()
{
    cin>>m;
    for(int i=1;i<=m;i++)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vec[s].push_back(node{i,t,r});
    }
    dfs3(1,0);
    dfs4(1,0);
    for(int i=1;i<=m;i++)
    {
        cout<<ans[i]<<'\n';
    }
    return;
}
void solve3()
{
    cin>>m;
    for(int i=1;i<=m;i++)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vec[s].push_back(node{i,t,r});
    }
    for(int i=1;i<=n;i++)
    {
        cnt=0;
        for(int j=1;j<=n;j++)
        {
            nm[j]=0;
            deg[j]=0;
            e[j].clear();
            f[j].clear();
        }
        dfs2(i,0);
        int num=n;
        while(num!=0)
        {
            vector<pd>us;
            vector<int>uss;
            for(int j=1;j<=n;j++)
            {
                if(deg[j]==0)
                {
                    deg[j]=-1;
                    num--;
                    uss.push_back(j);
                    pd nw;
                    nw.id=j;
                    for(int k=0;k<e[j].size();k++)
                    {
                        nw.vec.push_back(id[e[j][k]]);
                    }
                    sort(nw.vec.begin(),nw.vec.end());
                    reverse(nw.vec.begin(),nw.vec.end());
                    us.push_back(nw);
                }
            }
            sort(us.begin(),us.end(),cmp);
            for(int i=0;i<us.size();i++)
            {
                cnt++;
                for(int j=i;j<us.size();j++)
                {
                    if(cmp(us[i],us[j])==0)
                    id[us[j].id]=cnt;
                    else
                    break;
                    i=j;
                }
            }
            for(int j=0;j<uss.size();j++)
            {
                for(int k=0;k<f[uss[j]].size();k++)
                {
                    deg[f[uss[j]][k]]--;
                }
            }
        }
        for(int j=1;j<=n;j++)
        {
            nm[id[j]]++;
        }
        for(int j=n;j>=1;j--)
        {
            nm[j]+=nm[j+1];
        }
        for(int j=1;j<=n;j++)
        {
            id[j]=nm[id[j]+1]+1;
        }
        for(int j=0;j<vec[i].size();j++)
        {
            ans[vec[i][j].id]=(id[vec[i][j].y]<=vec[i][j].r);
        }
    }
    for(int i=1;i<=m;i++)
    {
        cout<<ans[i]<<'\n';
    }
    return;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        cin>>u[i]>>v[i];
        edge[u[i]].push_back(v[i]);
        edge[v[i]].push_back(u[i]);
    }
    pre();
    if(c==1)
    {
        solve();
    }
    else if(c==2)
    {
        solve2();
    }
    else
    {
        solve3();
    }
    return 0;
}