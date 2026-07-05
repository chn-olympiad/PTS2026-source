#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
using namespace std;
const int N=5001,mod=998244353,M=10000;
int inv[N],tot,head[N],nxt[M],to[M],dp1[N],dp2[N],d[N],dp3[N][N],dp4[N],dp5[N];
void add(int u,int v)
{
    nxt[tot]=head[u];
    to[tot]=v;
    head[u]=tot++;
}
void work(int&x,int y)
{
    x+=y;
    if (x>=mod) x-=mod;
}
int power(int x)
{
    int y,z,i;
    y=1;
    z=x;
    for (i=mod-2;i;i>>=1)
    {
        if (i&1) y=(long long)y*z%mod;
        z=(long long)z*z%mod;
    }
    return y;
}
void dfs1(int u,int f)
{
    int i,v,s,j,k,p,x;
    d[u]=1;
    for (i=head[u];i>=0;i=nxt[i])
    {
        v=to[i];
        if (v==f) continue;
        dfs1(v,u);
        d[u]=max(d[u],d[v]+1);
    }
    if (d[u]==1)
    {
        dp3[u][1]=1;
        return;
    }
    s=0;
    dp4[0]=1;
    for (i=head[u];i>=0;i=nxt[i])
    {
        v=to[i];
        if (v==f) continue;
        for (j=0;j<=s+d[v];j++) dp5[j]=0;
        for (j=0;j<=s;j++) for (k=1;k<=d[v];k++) work(dp5[j+k],(long long)dp4[j]*dp3[v][k]%mod);
        s+=d[v];
        for (j=0;j<=s;j++) dp4[j]=dp5[j];
    }
    for (i=1;i<=d[u];i++) dp3[u][i]=0;
    for (i=head[u];i>=0;i=nxt[i])
    {
        v=to[i];
        if (v==f) continue;
        for (j=1;!dp3[v][j];j++);
        p=j;
        for (j=0;j<=s-d[v];j++) dp5[j]=dp4[j+p];
        x=power(dp3[v][p]);
        for (j=0;j<=s-d[v];j++)
        {
            dp5[j]=(long long)dp5[j]*x%mod;
            for (k=1;k<=d[v]-p&&j+k<=s-d[v];k++) work(dp5[j+k],mod-(long long)dp5[j]*dp3[v][k+p]%mod);
        }
        for (j=1;j<=d[v];j++) for (k=0;k<=s-d[v];k++)
        {
            x=(long long)dp3[v][j]*dp5[k]%mod*j%mod*inv[j+k]%mod;
            work(dp1[u],mod-x);
            work(dp2[u],x);
            work(dp2[v],mod-x);
            work(dp3[u][j+1],x);
        }
    }
}
void dfs2(int u,int f)
{
    int i,v;
    for (i=head[u];i>=0;i=nxt[i])
    {
        v=to[i];
        if (v==f) continue;
        work(dp2[v],dp2[u]);
        dfs2(v,u);
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int i,c,T,n,u,v,ans;
    inv[1]=1;
    for (i=2;i<N;i++) inv[i]=(long long)inv[mod%i]*(mod-mod/i)%mod;
    for (scanf("%d%d",&c,&T);T;T--)
    {
        scanf("%d",&n);
        tot=0;
        for (i=1;i<=n;i++) head[i]=-1;
        for (i=0;i<n-1;i++)
        {
            scanf("%d%d",&u,&v);
            add(u,v);
            add(v,u);
        }
        for (i=1;i<=n;i++) dp1[i]=dp2[i]=0;
        dfs1(1,0);
        dfs2(1,0);
        ans=0;
        for (i=1;i<=n;i++) work(ans,(dp1[i]+dp2[i])%mod);
        printf("%d\n",ans);
    }
    return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/