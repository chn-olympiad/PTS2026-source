#include <bits/stdc++.h>
using namespace std;
const int MAXN = 255;
int n,m,a[MAXN],b[MAXN];
namespace s1{
int cur[MAXN*5];
int len,opt[MAXN];
int flag;
void solve(int l,int r)
{
    if (flag) return ;
    if (r-l+1==m)
    {
        for (int i=1;i<=m;i++)
            if (cur[l+i-1]!=b[i]) return ;
        flag = 1;
        printf("Yes\n");
        for (int i=1;i<=len;i++) printf("%d ",opt[i]);printf("\n");
        return ;
    }
    int x = cur[r+1];
    cur[r+1] = cur[l]^cur[l+1];
    opt[++len] = 1;
    solve(l+2,r+1);
    len --;
    cur[r+1] = x;
    x = cur[l-1];
    cur[l-1] = cur[r]^cur[r-1];
    opt[++len] = 2;
    solve(l-1,r-2);
    len --;
    cur[l-1] = x;
}
void work()
{
    scanf("%d%d",&n,&m);
    for (int i=1;i<=n;i++) scanf("%d",a+i);
    for (int i=1;i<=m;i++) scanf("%d",b+i);
    for (int i=n*2+1;i<=n*3;i++) cur[i] = a[i-n*2];
    flag= 0,len =0 ,solve(n*2+1,n*3);
    if (flag==0) printf("No\n");
}
}
namespace s2{

void work()
{
    scanf("%d%d",&n,&m);
    for (int i=1;i<=n;i++) scanf("%d",a+i);
    for (int i=1;i<=m;i++) scanf("%d",b+i);
    int sum = 0;
    for (int i=1;i<=n;i++)
        sum ^= a[i];
    if (sum==b[1]) 
    {
        printf("Yes\n");
        for (int i=1;i<=n-m;i++)
            printf("1 ");
        printf("\n");
    }
    else printf("No\n");
}
}
namespace s3{
int f[255][255][255][2];
int dfs(int x,int y,int z,int tp)
{
    if (~f[x][y][z][tp]) return f[x][y][z][tp];
    if (x==1&&y==1&&z==0) return f[x][y][z][tp] = (tp==0);
    if (x==0&&y==1&&z==1) return f[x][y][z][tp] = (tp==1);
    int res = 0;
    if (x>=2) res |= dfs(x-2,y,z+1,tp);
    else if (x==0&&y>=2) res |= dfs(y-2,z,1,tp^1); 
    if (z>=2) res |= dfs(x+1,y,z-2,tp);
    else if (z==0&&y>=2) res |= dfs(1,x,y-2,tp^1);
    return f[x][y][z][tp] = res; 
}
int s[MAXN];
void pt(int x,int y,int z,int tp)
{
    if (x+y+z==2) return ;
    if (x>=2)
    {
        if (dfs(x-2,y,z+1,tp))
        {
            printf("1 ");
            pt(x-2,y,z+1,tp);
            return ;
        }
    }
    else if (x==0&&y>=2)
    {
        if (dfs(y-2,z,1,tp^1))
        {
            printf("1 ");
            pt(y-2,z,1,tp^1);
            return ;
        }
    }
    if (z>=2) 
    {
        if (dfs(x+1,y,z-2,tp))
        {
            printf("2 ");
            pt(x+1,y,z-2,tp);
            return ;
        }
    }
    else if (z==0&&y>=2)
    {
        if (dfs(1,x,y-2,tp^1))
        {
            printf("2 ");
            pt(1,x,y-2,tp^1);
            return ;
        }
    }
}
void work()
{
    scanf("%d%d",&n,&m);
    for (int i=0;i<=n+1;i++) s[i] = 0;
    for (int i=1;i<=n;i++) scanf("%d",a+i),s[i] = s[i-1]^a[i];
    for (int i=1;i<=m;i++) scanf("%d",b+i);
    for (int l=1;l<=n;l++)
        for (int r=l;r<=n;r++)
        {
            if (r-l+1==n) continue ;
            int t1 = s[r]^s[l-1];
            int t2 = s[n]^t1;
            if(b[1]==t1&&b[2]==t2)
            {
                if (dfs(l-1,r-l+1,n-r,1)==1)
                {
                    printf("Yes\n");
                    pt(l-1,r-l+1,n-r,1);
                    printf("\n");
                    return ;
                }
            }
            if (b[1]==t2&&b[2]==t1)
            {
                if (dfs(l-1,r-l+1,n-r,0)==1)
                {
                    printf("Yes\n");
                    pt(l-1,r-l+1,n-r,0);
                    printf("\n");
                    return ;
                }
            }
        }
    printf("No\n");
}
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    scanf("%d%d",&c,&t);
    if (4<=c&&c<=6) memset(s3::f,-1,sizeof(s3::f));
    while (t--)
    {
        if (c<=2||17<=c&&c<=19) s1::work();
        else if (c==3) s2::work();
        else if(4<=c&&c<=6) s3::work();
    }
    return 0;
}