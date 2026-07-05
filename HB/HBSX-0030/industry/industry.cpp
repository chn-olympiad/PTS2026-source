#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
struct edge
{
    int v,nt;
}e[N<<1];
int head[N],tot;
void add(int u,int v)
{
    e[++tot]={v,head[u]};
    head[u]=tot;
}
int deep[N],sz[N],son[N],f[N];
void dfs1(int u,int fa)
{
    sz[u]=1;
    f[u]=fa;
    deep[u]=deep[fa]+1;
    for(int i=head[u];i;i=e[i].nt)
    {
        int v=e[i].v;
        if(v==fa)continue;
        dfs1(v,u);
        sz[u]+=sz[v];
        if(sz[v]>sz[son[u]])son[u]=v;
    }
}
int top[N];
void dfs2(int u,int t)
{
    top[u]=t;
    if(son[u])dfs2(son[u],t);
    for(int i=head[u];i;i=e[i].nt)
    {
        int v=e[i].v;
        if(v==f[u]||v==son[u])continue;
        dfs2(v,v);
    }
}
int lca(int u,int v)
{
    while(top[u]!=top[v])
    {
        if(deep[top[u]]>deep[top[v]])swap(u,v);
        v=f[top[v]];
    }
    if(deep[u]>deep[v])swap(u,v);
    return u;
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int c,rt=0,lt=0;
    cin>>c;
    int n,m;
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        add(u,v),add(v,u);
        if(c==1)
        {
            if(rt==0)rt=u,lt=v;
            else if(rt!=u&&rt!=v)rt=lt;
        }
    }
    dfs1(1,0);
    dfs2(1,1);
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(c==1)
        {
            if(ox==0&&oy==0)
            {
                if(s==t)cout<<"1\n";
                else if(s==rt&&r>=2)cout<<"1\n";
                else if(t==rt&&r>=2)cout<<"1\n";
                else if(r>=3)cout<<"1\n";
                else cout<<"0\n";
            }
            if((ox==1&&oy==0)||(ox==0&&oy==1))
            {
                if(s==t)cout<<"1\n";
                else if(s==rt||t==rt)
                {
                    if(r==1)cout<<"1\n";
                    else cout<<"2\n";
                }
                else 
                {
                    if(r==1)cout<<"1\n";
                    else if(r==2)cout<<"2\n";
                    else cout<<"3\n";
                }
            }
            if(ox==1&&oy==1)
            {
                if(s==t)cout<<"1\n";
                else if(s==rt||t==rt)
                {
                    if(r==1)cout<<"2\n";
                    else cout<<"4\n";
                }
                else
                {
                    if(r==1)cout<<"3\n";
                    else if(r==2)cout<<"7\n";
                    else cout<<"9\n";
                }
            }
        }
        if(c==2)
        {
            if(ox==0&&oy==0)
            {
                if(s==t)cout<<"1\n";
                else cout<<"0\n";
            }
            else if((ox==1&&oy==0)||(ox==0&&oy==1))cout<<"1\n";
            else cout<<deep[s]+deep[t]-2*deep[lca(s,t)]+1<<'\n';
        }
    }
    return 0;
}