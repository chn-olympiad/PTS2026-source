#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
#define ull unsigned long long
#define ll long long
using namespace std;
const int N = 1e5+5;
int c,n,m;
int d[N],f[N][20],du[N],hd[N],cnt;
struct node{int to,nex;}e[N<<1];
inline void add(int u,int v)
{e[++cnt] = {v,hd[u]};hd[u] = cnt;}
void dfs(int u,int fa)
{
    d[u] = d[fa]+1;f[u][0] = fa;
    for(int i = 1;i < 20;i++)f[u][i] = f[f[u][i-1]][i-1];
    for(int i = hd[u],v;i;i = e[i].nex)if((v = e[i].to) != fa)
        dfs(v,u);
}
void get(int *a,int &tot,int x,int y)
{
    tot = 0;
    while(x != y)
        if(d[x] > d[y])a[++tot] = x,x = f[x][0];
        else a[++tot] = y,y = f[y][0];
    a[++tot] = x;
}
int lca(int x,int y)
{
    if(d[x] < d[y])swap(x,y);
    for(int i = 19;~i;i--)if(d[x]-(1<<i) >= d[y])x = f[x][i];
    if(x == y)return x;
    for(int i = 19;~i;i--)if(f[x][i] != f[y][i])x = f[x][i],y = f[y][i];
    return f[x][0];
}
int dis(int x,int y){return d[x]+d[y]-2*d[lca(x,y)]+1;}
char buf[1<<21],*p1,*p2;
inline int rd()
{
    char c;int f = 1;
    while(!isdigit(c = getchar()))if(c=='-')f = -1;
    int x = c^48;
    while(isdigit(c = getchar()))x = x*10+(c^48);
    return x*f;
}
inline char gc()
{char c;while((c = getchar()) <= ' ');return c;}
namespace sub1
{
    int a[N],b[N],rt;
    inline int F(int x,int y)
    {
        if(x == rt)return y==rt?1:2;
        return y==x?1:y==rt?2:3;
    }
    void solve()
    {
        for(int i = 1;i <= n;i++)if(du[i] == n-1)rt = i;
        while(m--)
        {
            int s = rd(),t = rd(),ox = rd(),oy = rd(),r = rd(),c1 = 0,c2 = 0,sum = 0;
            get(a,c1,s,ox?t:s);get(b,c2,t,oy?s:t);
            for(int i = 1;i <= c1;i++)for(int j = 1;j <= c2;j++)sum += F(a[i],b[j])<=r;
            printf("%d\n",sum);
        }
    }
}
namespace sub2
{
    void solve()
    {
        while(m--)
        {
            int s = rd(),t = rd(),ox = rd(),oy = rd(),r = rd();
            if(s == t)puts("1");
            else printf("%d\n",ox&&oy?dis(s,t):ox||oy?1:0);
        }
    }
}
namespace sub3
{
    int a[N],b[N],id[N],ans[2005][2005],bj[2005][2005];
    ull hs[N];
    vector<int> vc[N];
    inline ull R(ull x)
    {
        ull Base = 1145141919810ll;
        x ^= Base;
        x ^= x<<11;x ^= x>>3;x ^= x<<7;
        x ^= Base;
        return x;
    }
    inline int pd(int x,int y)
    {
        if(hs[x] == hs[y])return 0;
        if(bj[x][y] != -2)return bj[x][y];
        for(int i = 0;i < min(vc[x].size(),vc[y].size());i++)
        {
            int u = vc[x][i],v = vc[y][i];
            if(hs[u] != hs[v])return pd(u,v);
        }
        return bj[x][y] = vc[x].size() > vc[y].size();
    }
    void dfs(int u,int fa)
    {
        vc[u].clear();hs[u] = 1919810;
        for(int i = hd[u],v;i;i = e[i].nex)if((v = e[i].to) != fa)
        {
            dfs(v,u);vc[u].push_back(v);
            hs[u] *= R(hs[v])+114;
        }
        sort(vc[u].begin(),vc[u].end(),[](int x,int y){return pd(x,y);});
    }
    void sol(int x)
    {
        for(int i = 1;i <= n;i++)for(int j = 1;j <= n;j++)bj[i][j] = -2;
        for(int i = 1;i <= n;i++)vc[i].clear(),id[i] = i;
        dfs(x,0);
        sort(id+1,id+n+1,[](int x,int y){return pd(x,y);});
        for(int i = 1;i <= n;i++)
        {
            ans[x][i] = 1;
            for(int j = 1;j <= n;j++)ans[x][i] += pd(j,i);
        }
    }
    void solve()
    {
        for(int i = 1;i <= n;i++)sol(i);
        while(m--)
        {
            int s = rd(),t = rd(),ox = rd(),oy = rd(),r = rd(),c1 = 0,c2 = 0,sum = 0;
            get(a,c1,s,ox?t:s);get(b,c2,t,oy?s:t);
            for(int i = 1;i <= c1;i++)for(int j = 1;j <= c2;j++)sum += ans[a[i]][b[j]]<=r;
            printf("%d\n",sum);
        }
    }
}
int main()
{
     freopen("industry.in","r",stdin);
     freopen("industry.out","w",stdout);
    c = rd();n = rd();
    for(int i = 1;i < n;i++)
    {int u = rd(),v = rd();add(u,v);add(v,u);du[u]++;du[v]++;}
    m = rd();dfs(1,0);
    if(c == 1)return sub1::solve(),0;
    if(c == 2)return sub2::solve(),0;
    sub3::solve();
    return 0;
}