#include<bits/stdc++.h>
using namespace std;
#define p 998244353
vector<int>g[5001];
int c,t,n,l[5001][5001],di[5001],da[5001],son[5001],tmp[5001][5001],f[5001],dis[2][5001],das[2][5001],tt[5001],ft[5001],ans[5001];
int qp(int a,int b)
{
    int res=1;
    for(;b;b>>=1)
    {
        if(b&1)res=1ll*res*a%p;
        a=1ll*a*a%p;
    }
    return res;
}
void dfs1(int u,int fa)
{
    da[u]=son[u]=ans[u]=0;
    di[u]=n+1;
    for(int&v:g[u])
    {
        if(v==fa)continue;
        dfs1(v,u);
        di[u]=min(di[u],di[v]);
        da[u]=max(da[u],da[v]);
        if(da[v]-di[v]>da[son[u]]-di[son[u]])son[u]=v;
    }
    ++da[u];
    if(!son[u])di[u]=0;
    ++di[u];
}
void dfs2(int u,int fa)
{
    int cnt=0;
    for(int&v:g[u])
    {
        if(v==fa)continue;
        dfs2(v,u);
        ++cnt;
    }
    if(!cnt)
    {
        l[u][1]=1;
        return;
    }
    if(cnt==1)
    {
        for(int i=di[u];i<=da[u];i++)l[u][i]=l[son[u]][i-1];
        ans[son[u]]=1;
        return;
    }
    for(int i=dis[0][0]=di[son[u]];i<=(das[0][0]=da[son[u]]);i++)tmp[0][i]=l[son[u]][i];
    tt[cnt=0]=son[u];
    for(int&v:g[u])
    {
        if(v==fa||v==son[u])continue;
        tt[++cnt]=v;
    }
    for(int i=1,v;i<cnt;i++)
    {
        v=tt[i];
        for(int j=dis[0][i]=dis[0][i-1]+di[v];j<=(das[0][i]=das[0][i-1]+da[v]);j++)tmp[i][j]=0;
        for(int j=dis[0][i];j<=das[0][i];j++)for(int k=di[v];k<=da[v];k++)(tmp[i][j]+=1ll*tmp[i-1][j-k]*l[v][k]%p)%=p;
    }
    for(int i=dis[1][cnt]=di[tt[cnt]];i<=(das[1][cnt]=da[tt[cnt]]);i++)
    {
        for(int j=dis[0][cnt-1];j<=das[0][cnt-1];j++)
        {
            (l[u][i+1]+=1ll*l[tt[cnt]][i]*tmp[cnt-1][j]%p*i%p*qp(i+j,p-2)%p)%=p;
            (ans[tt[cnt]]+=1ll*l[tt[cnt]][i]*tmp[cnt-1][j]%p*i%p*qp(i+j,p-2)%p)%=p;
        }
        f[i]=l[tt[cnt]][i];
    }
    for(int i=cnt-1,v;i;i--)
    {
        v=tt[i];
        for(int j=dis[0][i-1]+dis[1][i+1];j<=das[0][i-1]+das[1][i+1];j++)ft[j]=0;
        for(int j=dis[1][i+1];j<=das[1][i+1];j++)for(int k=dis[0][i-1];k<=das[0][i-1];k++)(ft[j+k]+=1ll*f[j]*tmp[i-1][k]%p)%=p;
        for(int j=di[v];j<=da[v];j++)
        {
            for(int k=dis[0][i-1]+dis[1][i+1];k<=das[0][i-1]+das[1][i+1];k++)
            {
                (l[u][j+1]+=1ll*l[v][j]*ft[k]%p*j%p*qp(j+k,p-2)%p)%=p;
                (ans[v]+=1ll*l[v][j]*ft[k]%p*j%p*qp(j+k,p-2)%p)%=p;
            }
        }
        for(int j=das[1][i]=das[1][i+1]+da[v];j>=(dis[1][i]=dis[1][i+1]+di[v]);j--)for(int k=di[v];k<=da[v];k++)(f[j]+=1ll*f[j-k]*l[v][k]%p)%=p;
    }
    for(int i=di[son[u]];i<=da[son[u]];i++)
    {
        for(int j=dis[1][1];j<=das[1][1];j++)
        {
            (l[u][i+1]+=1ll*l[son[u]][i]*f[j]%p*i%p*qp(i+j,p-2)%p)%=p;
            (ans[son[u]]+=1ll*l[son[u]][i]*f[j]%p*i%p*qp(i+j,p-2)%p)%=p;
        }
    }
    for(int i=0;i<=n;i++)tmp[0][i]=0;
    for(int i=0;i<=n;i++)f[i]=0;
}
void dfs3(int u,int fa)
{
    (ans[0]+=ans[u])%=p;
    for(int&v:g[u])
    {
        if(v==fa)continue;
        ans[v]=(1-ans[v]+p)%p;
        (ans[v]+=ans[u])%=p;
        dfs3(v,u);
    }
    g[u].clear();
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&t);
    da[son[0]]=-1;
    while(t--)
    {
        scanf("%d",&n);
        ans[0]=0;
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)l[i][j]=0;
        for(int i=1,x,y;i<n;i++)
        {
            scanf("%d%d",&x,&y);
            g[x].push_back(y);
            g[y].push_back(x);
        }
        dfs1(1,0);
        dfs2(1,0);
        dfs3(1,0);
        printf("%d\n",ans[0]);
    }
    return 0;
}
/*
0 1
18
16 13
3 6
9 1
2 1
12 1
11 4
7 17
8 6
8 12
2 4
11 17
14 15
5 6
10 7
7 13
13 14
18 8

*/