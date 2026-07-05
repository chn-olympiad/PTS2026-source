#include<iostream>
#include<cstring>
#include<algorithm>
using namespace std;
struct edge
{
    int to,nxt;
}e[200005];
int head[100005],ed,fa[100005][20],dph[100005],ox,oy,s,t,r,d[100005],son[15][15][15],rk[100005],n;
bool cmp(int x,int y)
{
    for(int i=n;i>=0;i--)
        for(int j=n;j>=0;j--)
            if(son[x][i][j]!=son[y][i][j])
                return (son[x][i][j]>son[y][i][j]);
    return x<y;
}
void add(int u,int v)
{
    e[++ed].to=v;
    e[ed].nxt=head[u];
    head[u]=ed;
    return ;
}
void dfs(int x,int f)
{
    dph[x]=dph[f]+1;
    fa[x][0]=f;
    for(int i=1;i<=17;i++)
        fa[x][i]=fa[fa[x][i-1]][i-1];
    for(int i=head[x];i;i=e[i].nxt)
    {
        if(e[i].to!=f)
            dfs(e[i].to,x);
    }
    return ;
}
void dfs1(int x,int f)
{
    int cnt=0;
    for(int i=head[x];i;i=e[i].nxt)
    {
        if(e[i].to!=f)
        {
            cnt++;
            dfs1(e[i].to,x);
            for(int j=1;j<=n;j++)
                for(int k=1;k<=n;k++)
                    son[x][j][k]+=son[e[i].to][j-1][k];
        }
    }
    son[x][0][cnt]++;
    return ;
}
int lca(int x,int y)
{
    if(dph[x]>dph[y])
        swap(x,y);
    for(int i=17;i>=0;i--)
    {
        if(dph[fa[y][i]]>=dph[x])
            y=fa[y][i];
    }
    if(x==y)
        return x;
    for(int i=17;i>=0;i--)
    {
        if(fa[x][i]!=fa[y][i])
        {
            x=fa[x][i];
            y=fa[y][i];
        }
    }
    return fa[x][0];
}
void solve1()
{
    if(ox!=oy)
    {
        cout<<1<<"\n";
        return ;
    }
    if(ox==0&&oy==0)
    {
        if(s==t)
            cout<<1<<"\n";
        else
            cout<<0<<"\n";
        return ;
    }
    if(ox==1&&oy==1)
    {
        int ans=dph[s]+dph[t]-2*dph[lca(s,t)]+1;
        cout<<ans<<"\n";
        return ;
    }
    return ;
}
void solveA(int rt)
{
    if(ox==0&&oy==0)
    {
        if(s==t)
        {
            cout<<1<<"\n";
            return ;
        }
        if(s==rt)
        {
            cout<<1<<"\n";
            return ;
        }
        if(r==2)
        {
            if(t==rt)   cout<<1<<"\n";
            else    cout<<0<<"\n";
            return ;
        }
        cout<<1<<"\n";
        return ;
    }
    if(ox!=oy)
    {
        if(s==t)
        {
            cout<<1<<"\n";
            return ;
        }
        if(s==rt)
        {
            cout<<2<<"\n";
            return ;
        }
        if(s!=rt)
        {
            if(t==rt)
                cout<<2<<"\n";
            else
                cout<<min(r,3)<<"\n";
            return ;
        }
    }
    if(s==t)
    {
        cout<<1<<"\n";
        return ;
    }
    if(s==rt||t==rt)
        cout<<4<<"\n";
    else
    {
        if(r==2)
            cout<<7<<"\n";
        else
            cout<<9<<"\n";
    }
    return ;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int m,u,v,mi,c;
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        cin>>u>>v;
        add(u,v);
        add(v,u);
        d[u]++;d[v]++;
    }
    dfs(1,0);
    for(int i=1;i<=n;i++)
        if(d[i]==n-1)
            mi=i;
    cin>>m;
    for(int i=1;i<=m;i++)
    {
        cin>>s>>t>>ox>>oy>>r;
        if(r==1)
        {
            solve1();
            continue;
        }
        if(c==1)
        {
            solveA(mi);
            continue;
        }
        int flag=0;
        for(int j=1;j<=n;j++)
            rk[j]=j;
        memset(son,0,sizeof(son));
        dfs1(s,0);
        sort(rk+1,rk+n+1,cmp);
        for(int j=1;j<=r;j++)
            if(rk[j]==t)
        {
            flag=1;
            break;
        }
        cout<<flag<<"\n";
    }
    return 0;
}
