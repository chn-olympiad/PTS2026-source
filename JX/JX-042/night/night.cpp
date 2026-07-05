#include<bits/stdc++.h>
#define DEBUG
#ifdef DEBUG
#define perr(...) fprintf(stderr,__VA_ARGS__)
#else
#define perr(...) void(0)
#endif
using namespace std;
const int mn=255;
int n,m;
int a[mn],b[mn];
int ops[mn],tp;
bool svd;
void dfs(int l,int r)
{
    if(r-l+1==m)
    {
        svd=1;
        for(int k=1;k<=m;k++)
        {
            if(a[l+k-1]!=b[k])
            {
                svd=0;
            }
        }
        return;
    }
    int t=a[r+1];
    a[r+1]=a[l]^a[l+1];
    ops[++tp]=1;
    dfs(l+2,r+1);
    if(svd)return;
    --tp;
    a[r+1]=t;
    t=a[l-1];
    a[l-1]=a[r]^a[r-1];
    ops[++tp]=2;
    dfs(l-1,r-2);
    if(svd)return;
    --tp;
    a[l-1]=t;
}
void solve12()
{
    scanf("%d %d",&n,&m);
    for(int i=1;i<=n;i++)scanf("%d",&a[i+n]);
    for(int i=1;i<=m;i++)scanf("%d",&b[i]);
    svd=0;
    tp=0;
    dfs(n+1,n+n);
    if(!svd)puts("No");
    else
    {
        puts("Yes");
        for(int i=1;i<=tp;i++)
        {
            printf("%d ",ops[i]);
        }
        puts("");
    }
}
void solve3()
{
    scanf("%d %d",&n,&m);
    int t=0;
    for(int i=1;i<=n;i++)
    {
        scanf("%d",&a[i]);
        t^=a[i];
    }
    for(int i=1;i<=m;i++)scanf("%d",&b[i]);
    if(t==b[1])
    {
        puts("Yes");
        for(int i=1;i<=n-m;i++)printf("1 ");
        puts("");
    }
    else puts("No");
}
int f[mn][mn][2];
void O(int x,int y)
{
    if(f[x][y][0])return;
    int t=f[x][y][1];
    // assert(t);
    // assert(t+1<=y);
    for(int i=1;i<=(y-t)/3-1;i++)printf("2 2 1 ");
    printf("2 2 ");
    O(x-1,t);
    printf("1 ");
}
void solveb()
{
    scanf("%d %d",&n,&m);
    memset(f,0,sizeof(f));
    for(int i=1;i<=n;i++)
    {
        scanf("%d",&a[i]);
        a[i]^=a[i-1];
    }
    for(int i=1;i<=m;i++)scanf("%d",&b[i]);
    f[3][3][0]=-1;
    for(int i=4;i<=m;i++)
    {
        for(int pre=1;pre<=n;pre++)
        {
            if(f[i-1][pre][0] && ((a[pre+1]^a[pre])==b[i]))f[i][pre+1][0]=pre;
            for(int nxt=pre+4;nxt<=n;nxt+=3)
            {
                if((f[i-1][pre][0] || f[i-1][pre][1]) && ((a[nxt]^a[pre])==b[i]))f[i][nxt][1]=pre;
            }
            // printf("%d\n")
        }
    }
    if(!f[m][n][1] && !f[m][n][0])
    {
        puts("No");
    }
    else
    {
        puts("Yes");
        O(m,n);
        puts("");
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    scanf("%d %d",&c,&T);
    while(T--)
    {
        if(c<=2)
        {
            solve12();
            continue;
        }
        if(c==3)
        {
            solve3();
            continue;
        }
        solveb();
    }
}