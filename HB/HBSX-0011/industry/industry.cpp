#include <bits/stdc++.h>
using namespace std;
struct edge
{
    int v,nxt;
}e[200001];
int c,n,m,u,v,s,t,ox,oy,r,h[100001],d[100001],fa[100001],dep[100001],dfn[100001],id[100001],siz[100001],mx=0,cnt=0,rt=0,dfc=0;
unsigned long long f[100001],g[100001];
bool cmp(unsigned long long x,unsigned long long y)
{
    return x>y;
}

void add_edge(int u,int v)
{
    e[++cnt].nxt=h[u];
    e[cnt].v=v;
    h[u]=cnt;
}

void dfs1(int x,int pr)
{
    fa[x]=pr,dep[x]=dep[pr]+1;
    for(int i=h[x];i;i=e[i].nxt)
        if(e[i].v!=pr)dfs1(e[i].v,x);
}

void dfs2(int x,int pr)
{
    dfn[x]=++dfc,siz[x]=1,id[dfn[x]]=x;
    for(int i=h[x];i;i=e[i].nxt)
        if(e[i].v!=pr)dfs2(e[i].v,x),siz[x]+=siz[e[i].v];
    f[x]=1;
    for(int i=dfn[x]+1;i<=dfn[x]+siz[x]-1;i++)f[x]+=f[id[i]]*(n+1);
    g[x]=f[x];
}

int calc(int x,int y,int rt)
{
    if(x==rt&&y==rt)return 1;
    if(x==rt&&y!=rt)return 2;
    if(x!=rt&&y==rt)return 2;
    if(x!=rt&&y==x)return 1;
    return 3;
}

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for(int i=1;i<=n-1;i++)scanf("%d%d",&u,&v),add_edge(u,v),add_edge(v,u),d[u]++,d[v]++,mx=max(mx,d[u]),mx=max(mx,d[v]);
    dfs1(1,0);
    scanf("%d",&m);
    for(int i=1;i<=m;i++)
        {
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        int x=s,y=t;
        vector<int>p,nx,ny;
        while(dep[s]>dep[t])p.push_back(s),s=fa[s];
        while(dep[s]<dep[t])p.push_back(t),t=fa[t];
        while(s!=t)p.push_back(s),p.push_back(t),s=fa[s],t=fa[t];
        p.push_back(s);
        if(ox==0)nx.push_back(x);
        else nx=p;
        if(oy==0)ny.push_back(y);
        else ny=p;
        if(c==1)
           {
            if(rt==0)
                {
                for(int i=1;i<=n;i++)
                    if(d[i]==n-1)rt=i;
                }
            int ans=0;
            for(int i=0;i<(int)nx.size();i++)
                for(int j=0;j<(int)ny.size();j++)
                    if(calc(nx[i],ny[j],rt)<=r)ans++;
            printf("%d\n",ans);
           }
        else if(r==1)
           {
            if(ox==0&&oy==0)printf("0\n");
            else printf("%d\n",min((int)nx.size(),(int)ny.size()));
           }
        else
            {
            int ans=0;
            for(int i=0;i<(int)nx.size();i++)
                for(int j=0;j<(int)ny.size();j++)
                    {
                    dfc=0,dfs2(nx[i],0);
                    sort(g+1,g+n+1,cmp);
                    if(lower_bound(g+1,g+n+1,f[ny[j]],cmp)-g<=r)ans++;
                    }
            printf("%d\n",ans);
            }
        }
    return 0;
}
