#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 12;
int c,n,m;
vector<int> E[MAXN];
namespace s1{
int rt;
int check(int x,int y,int r)
{
    if (x==rt) 
    {
        if (y==x) return 1;
        else return r>=2;
    }
    else 
    {
        if (y==x)return r>=1;
        else if (y==rt) return r>=2;
        else return r>=3;
    }
}
void work()
{
    for (int i=1;i<=n;i++)
        if (E[i].size()==n-1) rt = i;
    scanf("%d",&m);
    while (m--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        int sx,tx,sy,ty;
        if (ox==0) sx = tx = s;
        else sx = s,tx = t;
        if (oy==0) sy = ty = t;
        else sy = s,ty = t;
        int x = sx;
        int ans = 0;
        while (1)
        {
            int y = sy;
            while (1)
            {
                ans += check(x,y,r);
                if (y==ty) break;
                if (y!=rt) y = rt;
                else y = ty;
            }
            if (x==tx) break;
            if (x!=rt) x = rt;
            else x = tx;
        }
        printf("%d\n",ans);
    }
}
}
namespace s2{
int dfn[MAXN],idx,dep[MAXN],st[MAXN][20],fa[MAXN],lg[MAXN];
void dfs(int u,int f)
{
    dfn[u] = ++idx;
    dep[u] = dep[f] + 1;
    fa[u] = f;
    st[idx][0] = u;
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==f) continue ;
        dfs(v,u);
    }
}
#define chs(x,y) (dep[x]<=dep[y]?x:y)
inline int lca(int x,int y)
{
    if (x==y) return x;
    if (dfn[x]>dfn[y]) swap(x,y);
    int k = lg[dfn[y]-dfn[x]];
    return fa[chs(st[dfn[x]+1][k],st[dfn[y]-(1<<k)+1][k])];
}
#define dis(x,y) (dep[x]+dep[y]-2*dep[lca(x,y)])
void work()
{
    dfs(1,0);
    for (int i=2;i<=n;i++) lg[i] = lg[i/2] + 1;
    for (int k=1;(1<<k)<=n;k++)
        for (int l=1;l+(1<<k)-1<=n;l++)
            st[l][k] = chs(st[l][k-1],st[l+(1<<(k-1))][k-1]);
    scanf("%d",&m);
    while (m--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if (ox==0&&oy==0)
        {
            if (s==t) printf("1\n");
            else printf("0\n");
        }
        else if (ox==0||oy==0) printf("1\n");
        else printf("%d\n",dis(s,t)+1);
    }
}
}
namespace s3{
int a[12][12];
int fa[MAXN];
int rt;
int dfn[MAXN],p[MAXN],sum[MAXN],idx;
int cmp(int x,int y);
int cmp(int x,int y)
{
    if (a[x][y]!=-2) return a[x][y];
    if (a[y][x]!=-2) return a[x][y] = -a[y][x];
    if (x==y) return a[x][y] = 0;
    int h[12],g[12],lh=0,lg=0;
    for (int i=dfn[x]+1;i<dfn[x]+sum[x];i++) h[++lh] = p[i];
    for (int i=dfn[y]+1;i<dfn[y]+sum[y];i++) g[++lg] = p[i];
    //cerr <<lh << lg << endl;
    sort(h+1,h+lh+1,cmp),sort(g+1,g+lg+1,cmp);
    for (int i=1;i<=min(lh,lg);i++)
    {
        if (cmp(h[i],g[i])==1) return a[x][y] = 1;
        if (cmp(h[i],g[i])==-1) return a[x][y] = -1;
    }
    if (lh==lg) return a[x][y] = 0;
    else if (lh>lg) return a[x][y] = 1;
    else return a[x][y] = -1;
}
void dfs(int u,int f)
{
    dfn[u] = ++idx;
    p[idx] = u;
    sum[u] = 1;
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==f) continue;
        dfs(v,u);
        sum[u] += sum[v];
    }
}
void work()
{
    scanf("%d",&m);
    while (m--)
    {
        for (int i=1;i<=n;i++) 
            for (int j=1;j<=n;j++)
                a[i][j] = -2;
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        idx = 0;
        dfs(s,0);
        int cr = 1;
        for (int i=1;i<=n;i++)
        {
            if (i==t) continue ;
            if (cmp(i,t)==1) cr ++;
            //cerr << cmp(i,t) << ' ';
        }
        if (cr<=r) printf("1\n");
        else printf("0\n");
    }
}
}
namespace s4{
int f[MAXN],g[MAXN],fa[MAXN];
void dfs(int u,int fat)
{
    fa[u] = fat;
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==fat) continue ;
        dfs(v,u);
        f[u] = max(f[u],f[v]+1);
    }
}
void dfs2(int u)
{
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==fa[u]) continue;
        g[v] = g[u] + 1;
        for (int j=0;j<E[u].size();j++)
        {
            int w = E[u][j];
            if (w==v||w==fa[u]) continue ;
            g[v] = max(g[v],f[w]+2);
        }
    }
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==fa[u]) continue;
        dfs2(v);
    }
}
int ht[MAXN];
void dfs3(int u,int f)
{
    ht[u] = 0;
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==f) continue ;
        dfs3(v,u);
        ht[u] = max(ht[u],ht[v]+1);
    }
}
bool cmp(int x,int y) {return ht[x]>ht[y];}
int a[MAXN<<1],b[MAXN<<1],la,lb;
void dfs4(int u,int f,int*p,int&len)
{
    sort(E[u].begin(),E[u].end(),cmp);
    p[++len] = 1;
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==f) continue ;
        dfs4(v,u,p,len);
    }
    p[++len] = 0;
}
int check(int s,int t)
{
    dfs3(s,0);
    la = 0;
    dfs4(t,s,a,la);
    for (int i=0;i<E[s].size();i++)
    {
        int v = E[s][i];
        lb = 0;
        if (v==s) continue ;
        dfs4(v,s,b,lb);
        int flag = 0;
        for (int i=1;i<=min(la,lb);i++)
        {
            if (a[i]>b[i]) 
            {
                flag = 1;
                break;
            }
            else if (a[i]<b[i]) return 0;
        }
        if (flag) continue ;
        if (la<lb) return 0;
    }
    return 1;
}
void work()
{
    dfs(1,0);
    dfs2(1);
    scanf("%d",&m);
    while (m--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if (r==1)
        {
            if (s==t) printf("1\n");
            else printf("0\n");
            continue ;
        }
        if (s==t) printf("1\n");
        else if (fa[s]!=t&&fa[t]!=s) printf("0\n");
        else 
        {
            int mx = 0,cnt = 0;
            for (int i=0;i<E[s].size();i++)
            {
                int v = E[s][i];
                int c;
                if (v==fa[s]) c = g[s]-1;
                else c = f[v];
                if (c==mx) cnt ++;
                else if (c>mx) mx = c,cnt = 1;
            }
            int cur = (t==fa[s])?g[s]-1:f[t];
            if (cnt>1)
            {
                if (check(s,t)) printf("1\n");
                else printf("0\n");
            }
            else 
            {
                if (cur==mx) printf("1\n");
                else printf("0\n");
            }
        }
    }
}
}
namespace s5{
int ht[MAXN],fa[MAXN];
void dfs3(int u,int f)
{
    fa[u] = f;
    ht[u] = 0;
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==f) continue ;
        dfs3(v,u);
        ht[u] = max(ht[u],ht[v]+1);
    }
}
bool cmp(int x,int y) {return ht[x]>ht[y];}
int a[MAXN<<1],b[MAXN<<1],la,lb;
void dfs4(int u,int f,int*p,int&len)
{
    sort(E[u].begin(),E[u].end(),cmp);
    if (len>700) return ;
    p[++len] = 1;
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==f) continue ;
        dfs4(v,u,p,len);
    }
    p[++len] = 0;
}
bool bijiao()
{
    for (int i=1;i<=min(la,lb);i++)
    {
        if (a[i]>b[i]) return 0;
        if (a[i]<b[i]) return 1;
    }
    return la < lb;
}
void work()
{
    scanf("%d",&m);
    while (m--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        dfs3(s,0);
        int cr = 1;
        la = 0;
        dfs4(t,fa[t],a,la);
        for (int i=1;i<=n;i++)
        {
            if (i==t) continue ;
            lb = 0;
            dfs4(i,fa[i],b,lb);
            if (bijiao()) cr ++;
        }
        if (cr<=r) printf("1\n");
        else printf("0\n");
    }
}
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for (int i=1;i<n;i++)
    {
        int u,v;
        scanf("%d%d",&u,&v);
        E[u].push_back(v),E[v].push_back(u);
    }
    if (c==1) s1::work();
    else if (c==2) s2::work();
    else if (c==5||c==6) s3::work();
    else if (c==3||c==4) s4::work();
    else if (c==7||c==8) s5::work();
    return 0;
}