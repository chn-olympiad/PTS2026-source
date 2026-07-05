#include <bits/stdc++.h>
using namespace std;
const int N=5005,P=998244353;

int c,T,n,f[N][N],g[2][N],sz[N],ans,mx[N],bk[N],ny[N];
vector<int> a[N];

int ksm(int x,int y)
{
    int z=1;
    while(y)
    {
        if(y&1)
            z=1ll*z*x%P;
        y>>=1;
        x=1ll*x*x%P;
    }
    return z;
}

void dfs(int x,int fa)
{
    sz[x]=1;
    if(a[x].size()==1 && x!=1)
    {
        mx[x]=1;
        f[x][1]=1;
        ans++;
        return;
    }
    
    for(int i=0;i<a[x].size();i++)
    {
        int y=a[x][i];
        if(y==fa)
            continue;
        dfs(y,x);
        sz[x]+=sz[y];
    }

    for(int i=1;i<=n;i++)
        g[0][i]=0;
    g[0][0]=1;
    bool id=0;
    for(int i=0;i<a[x].size();i++)
    {
        int y=a[x][i];
        if(y==fa)
            continue;
        id^=1;
        for(int j=0;j<=n;j++)
            g[id][j]=0;
        for(int j=1;j<=mx[y];j++)
            for(int k=j;k<=n;k++)
                (g[id][k]+=1ll*f[y][j]*g[!id][k-j]%P)%=P;
    }
    
    for(int i=0;i<a[x].size();i++)
    {
        int y=a[x][i];
        if(y==fa)
            continue;
        int sum=0,lst=1;
        for(int j=1;j<=mx[y];j++)
            ny[j]=ksm(f[y][j],P-2);
        while(!f[y][lst] && lst<=mx[y])
            lst++;
        if(f[y][lst])
        {
            for(int j=0;j<n;j++)
            {
                g[!id][j]=g[id][j+lst];
                if(!g[!id][j])
                    continue;
                for(int k=lst;k<=j+lst && k<=mx[y];k++)
                    if(k!=lst)
                        (g[!id][j]-=1ll*g[!id][j+lst-k]*f[y][k]%P)%=P;
                g[!id][j]=1ll*g[!id][j]*ny[lst]%P;
                for(int k=1;k+j<=n && k<=mx[y];k++)
                {
                    int p=1ll*g[!id][j]*f[y][k]%P*bk[k+j]%P*k%P;
                    (f[x][k+1]+=p)%=P;
                    (ans-=1ll*sz[y]*p%P)%=P;
                }
            }
        }
    }

    for(int i=n;i>=1;i--)
        if(f[x][i])
        {
            mx[x]=i;
            break;
        }
    if(x!=1)
        (ans+=sz[x])%=P;
}

int main( void )
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=5e3;i++)
        bk[i]=ksm(i,P-2);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        scanf("%d",&n);
        for(int i=1;i<=n;i++)
            a[i].clear();
        for(int i=1;i<n;i++)
        {
            int x,y;
            scanf("%d%d",&x,&y);
            a[x].push_back(y);
            a[y].push_back(x);
        }
        if(n==1)
        {
            printf("0\n");
            continue;
        }

        ans=0;
        dfs(1,0);
        int sum=0;
        printf("%d\n",(ans+P)%P);
        for(int i=1;i<=n;i++)
        {
            sum+=mx[i];
            for(int j=1;j<=mx[i];j++)
                f[i][j]=0;
        }
    }

    return 0;
}

/*
0 1
2
1 2
*/