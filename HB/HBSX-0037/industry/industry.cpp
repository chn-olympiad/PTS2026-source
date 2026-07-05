#include<bits/stdc++.h>
using namespace std;
const int mx=110+100;
int h[mx],cnt;
int n;
int fa0[mx];
int dep0[mx];
int fa[mx],dep[mx];
struct edge
{
    int to,nxt;
}e[2*mx];
int vis1[mx],vis2[mx],rat[mx];
int fread()
{
    int xxx=0,www=1;char chhh=getchar();
    while(chhh>'9'||chhh<'0') www=chhh=='-'?-1:1,chhh=getchar();
    while(chhh>='0'&&chhh<='9') xxx=xxx*10+(chhh-'0'),chhh=getchar();
    return xxx*www;
}
void build(int u,int v)
{
    e[++cnt].to=v;
    e[cnt].nxt=h[u];
    h[u]=cnt;
}
void getfa(int u,int f)
{
    fa0[u]=f;
    dep0[u]=dep0[f]+1;
    for(int i=h[u];i;i=e[i].nxt)
    {
        int v=e[i].to;
    if(v==fa0[u]) continue;
    getfa(v,u);
    }
}
void getvis1(int u,int v)
{
    if(dep0[v]>dep0[u]) swap(u,v);
    while(dep0[u]>dep0[v])

    {
        vis1[u]=1;
        u=fa0[u];
    }
    while(u!=v)
    {
        vis1[u]=1;
        vis1[v]=1;
        u=fa0[u];
        v=fa0[v];
    }
    vis1[u]=1;
}
void getvis2(int u,int v)
{
    if(dep0[v]>dep0[u]) swap(u,v);
    while(dep0[u]>dep0[v])

    {
        vis2[u]=1;
        u=fa0[u];
    }
    while(u!=v)
    {
        vis2[u]=1;
        vis2[v]=1;
        u=fa0[u];
        v=fa0[v];
    }
    vis2[u]=1;
}
int vdep[mx];
void getf(int u,int f)
{
    // vdep[u]=0;
    fa[u]=f;
    for(int i=h[u];i;i=e[i].nxt)
    {
        int v=e[i].to;
        if(v==f) continue;
        getf(v,u);
        // vdep[u]=max(vdep[u],vdep[v]+1);
    }
}
struct nnum
{
    int id;
    long long dx;
}nnuu[mx];
bool cmp(nnum aa,nnum bb)
{
    return aa.dx>bb.dx;
}
// long long dx[mx];
void getrank(int u)
{
    nnuu[u].dx=1;
    nnuu[u].id=u;
    for(int i=h[u];i;i=e[i].nxt)
    {
        int v=e[i].to;
        if(v==fa[u]) continue;
        getrank(v);
        nnuu[u].dx+=nnuu[v].dx*10;
    }
    // cout<<u<<' '<<nnuu[u].dx<<endl;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c=fread();
    n=fread();
    int uu=0,vv=0;
    int x=0;
    for(int i=1;i<n;i++)
    {
        int u=fread(),v=fread();
        if(uu!=0&&vv!=0&&x==0) 
        {
            if(uu==u) x=u;
            if(uu==v) x=v;
            if(vv==u) x=u;
            if(vv==v) x=v;
        }
        else uu=u,vv=v;
        build(u,v),build(v,u);
    }
    // if(c==1)
    // {
    //     int m=fread();
    //     while(m--)
    //     {
    //         int s=fread(),t=fread(),ox=fread(),oy=fread(),r=fread();
    //         if(ox==0)
    //         vis1[s]=1;
    //         else getvis1(s,t);
    //         if(oy==0) vis2[t]=0;
    //         else getvis2(s,t);
    //         if(r==1)
    //         {
    //             int 
    //         }
    //     }
    // }
    // if(c==1||c==5||c==6)
    {
        int m=fread();
        getfa(1,0);
        while(m--)
        {
            int s=fread(),t=fread(),ox=fread(),oy=fread();
            memset(vis1,0,sizeof(vis1));
            memset(vis2,0,sizeof(vis2));
            if(ox==0) vis1[s]=1;
            else
            {
                getvis1(s,t);
            }
            if(oy==0) vis2[t]=1;
            else
            {
                getvis2(s,t);
            }
            int r=fread();
            int ans=0;
            // for(int i=1;i<=n;i++) cout<<vis1[i]<<' '<<vis2[i]<<endl;
            for(int i=1;i<=n;i++)
            {
                if(!vis1[i]) continue;
                else getf(i,0),getrank(i);
                // for(int j=1;j<=n;j++) cout<<fa[j]<<' ';cout<<endl;
                int kk=0;
                sort(nnuu+1,nnuu+n+1,cmp);
                for(int j=1;j<=n;j++)
                {
                    if(nnuu[j].dx==nnuu[j-1].dx)
                    {
                        rat[nnuu[j].id]=rat[nnuu[j-1].id];
                    }
                    // rat[nnuu[j].id]=j-kk;
                    else rat[nnuu[j].id]=j;
                }
                for(int j=1;j<=n;j++)
                {
                    // cout<<rat[j];
                    if(vis2[j]==1&&rat[j]<=r) ans++;
                }
            }
            cout<<ans<<endl;
        }
        return 0;
    }
    return 0;
}