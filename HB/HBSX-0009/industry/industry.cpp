#include <bits/stdc++.h>
using namespace std;
const int maxn=2010;
int cid,n,m,x,y,s,t,ox,oy,lim;
vector<int> v[maxn],vec[maxn];
int f[maxn][maxn],c[maxn][maxn];
inline int cmp(int x,int y)//chk if bigger
{
    if(c[x][y]!=-1)return c[x][y];
    int fl=-1;
    for(int i=0;i<min((int)vec[x].size(),(int)vec[y].size());i++)
    {
        int nxt1=vec[x][i],nxt2=vec[y][i];
        if(cmp(nxt1,nxt2)){fl=1;break;}
        if(cmp(nxt2,nxt1)){fl=0;break;}
    }
    if(fl==-1)fl=((int)vec[x].size()>(int)vec[y].size());
    c[x][y]=fl;return fl;
}
int rt;
inline void getsub(int x,int fa,int rt)
{
    if(x!=rt)vec[rt].push_back(x);
    for(auto y:v[x])if(y!=fa)getsub(y,x,rt);
}
inline void dfs(int x,int fa)
{
    for(auto y:v[x])if(y!=fa)dfs(y,x);
    vec[x].clear();getsub(x,fa,x);
    sort(vec[x].begin(),vec[x].end(),[&](int x,int y){return cmp(x,y);});
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&cid,&n);
    for(int i=1;i<n;i++)scanf("%d%d",&x,&y),v[x].push_back(y),v[y].push_back(x);
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)for(int k=1;k<=n;k++)c[j][k]=-1;
        dfs(i,0);
        f[i][i]=1;int pre=i,cc=1;
        for(auto nw:vec[i])
        {
            if(!cmp(pre,nw))f[i][nw]=f[i][pre];
            else f[i][nw]=cc+1;
            cc++;pre=nw;
        }
    }
    scanf("%d",&m);
    while(m--)
    {
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&lim);
        if(f[s][t]<=lim)puts("1");
        else puts("0");
    }
    return 0;
}
