#include <iostream>
#include <vector>
#include <cstdio>
using namespace std;
int cid;
int n,m;
vector<int> g[200005];
int deg[200005],dep[200005];
int f[200005][25];
int ans=0;
void dfs(int x,int fa)
{
    dep[x]=dep[fa]+1;
    f[x][0]=fa;
    for(int i=1;(1<<i)<=dep[x];i++) f[x][i]=f[f[x][i-1]][i-1];
    for(int i=0;i<g[x].size();i++)
    {
        int y=g[x][i];
        if(y==fa) continue;
        dfs(y,x);
    }
}
int lca(int x,int y)
{
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=20;i>=0;i--)
    {
        if(dep[x]-dep[y]>=(1<<i)) x=f[x][i];
    }
    if(x==y) return x;
    for(int i=20;i>=0;i--)
    {
        if(f[x][i]!=f[y][i])
        {
            x=f[x][i],y=f[y][i];
        }
    }
    return f[x][0];
}
int dist(int x,int y)
{
    return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
void work()
{
    dfs(1,0);
    while(m--)
    {
        ans=0;
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(s==t)
        {
            ans++;
            cout<<ans<<endl;
            continue;
        }
        if(ox==0&&oy==0)
        {
            cout<<0<<endl;
            continue;
        }
        if(ox==0||oy==0)
        {
            ans++;
            cout<<ans<<endl;
            continue;
        }
        ans+=dist(s,t);
        cout<<ans<<endl;
    }
}
int ps[15],pt[15],cnts=0,cntt=0;
void work2()
{
    int rt=0;
    for(int i=1;i<=n;i++)
    {
        if(rt==0||deg[i]>deg[rt]) rt=i;
    }
    while(m--)
    {
        ans=0,cnts=0,cntt=0;
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(s==t)
        {
            if(r>=1) ans++;
            cout<<ans<<endl;
            continue;
        }
        if(ox==0)
        {
            ps[++cnts]=s;
        }
        else
        {
            ps[++cnts]=s;
            if(s!=rt) ps[++cnts]=rt;
            if(t!=rt) ps[++cnts]=t;
        }
        if(oy==0)
        {
            pt[++cntt]=t;
        }
        else
        {
            pt[++cntt]=t;
            if(t!=rt) pt[++cntt]=rt;
            if(s!=rt) pt[++cntt]=s;
        }
        for(int i=1;i<=cnts;i++)
        {
            for(int j=1;j<=cntt;j++)
            {
                int x=ps[i],y=pt[j],tmp=1e9;
                if(x==y) tmp=1;
                else if(x==rt) tmp=2;
                else if(x!=rt&&y==rt) tmp=2;
                else tmp=3;
                if(tmp<=r) ans++;
            }
        }
        cout<<ans<<endl;
    }
}
bool cmp[25][25],flag[25];
int a[25][25],cnt=0;
int len[25];
void solve(int x,int fa,int pos)
{
    for(int i=0;i<g[x].size();i++)
    {
        int y=g[x][i];
        if(y==fa) continue;
        a[pos][++cnt]=i;
        solve(y,x,pos);
    }
}
void dfs2(int x,int fa)
{
    int son=0;
    for(int i=0;i<g[x].size();i++)
    {
        int y=g[x][i];
        if(y==fa) continue;
        son++;
        dfs2(y,x);
    }
    cnt=0;
    if(son==0)
    {
        a[x][++cnt]=0;
    }
    solve(x,fa,x);
    len[x]=cnt;
    for(int i=1;i<=cnt;i++)
    {
        for(int j=1;j<=cnt-1;j++)
        {
            if(cmp[a[x][j+1]][a[x][j]]) swap(a[x][j],a[x][j+1]);
        }
    }
    for(int i=1;i<=n;i++)
    {
        if(len[i]==0||x==i) continue;
        bool check=false;
        for(int j=1;j<=min(len[x],len[i]);j++)
        {
            if(cmp[a[x][j]][a[i][j]]==true)
            {
                check=true;
                cmp[x][i]=true;
                break;
            }
            else if(cmp[a[i][j]][a[x][j]]==true)
            {
                check=true;
                cmp[i][x]=true;
                break;
            }
        }
        if(check) continue;
        if(len[x]>len[i]) cmp[x][i]=true;
        else if(len[x]<len[i]) cmp[i][x]=true;
    }
}
void work3()
{
    while(m--)
    {
        ans=0;
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        for(int i=0;i<=n;i++)
        {
            flag[i]=false;
            len[i]=0;
            for(int j=0;j<=n;j++)
            {
                cmp[i][j]=false;
                a[i][j]=0;
            }
        }
        for(int i=1;i<=n;i++) cmp[i][0]=true;
        dfs2(s,0);
        int tot=1;
        for(int i=1;i<=n;i++)
        {
            if(i==t) continue;
            if(cmp[i][t]) tot++;
        }
        if(tot<=r) ans++;
        cout<<ans<<endl;
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>cid;
    cin>>n;
    for(int i=1;i<=n-1;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }
    cin>>m;
    if(cid<=1)
    {
        work2();
        return 0;
    }
    if(cid<=2)
    {
        work();
        return 0;
    }
    work3();
    return 0;
}
