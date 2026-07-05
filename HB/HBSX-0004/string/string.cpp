#include <bits/stdc++.h>
using namespace std;
const int MAXN = 200 + 12;
int n,k,m;
char s[MAXN],t[MAXN];
namespace s1{
int cmp(int l,int r)
{
    int cl = min(r-l+1,n);
    for (int i=1,j=l;i<=cl;i++,j++)
    {
        if (s[i]<t[j]) return 1;
        if (s[i]>t[j]) return -1;
    }
    if (r-l+1==n) return 0;
    if (r-l+1<n) return -1;
    else return 1;
}
bool check()
{
    int flag = 0;
    for (int i=1,j=n;j<=m;i++,j++)
        if (cmp(i,j)==0) flag = 1;
    if (flag==0) return 0;
    int sum = 0;
    for (int l=1;l<=m;l++)
        for (int r=l;r<=m;r++)
            if (cmp(l,r)==-1) sum ++;
    return sum == k;
}
void work()
{
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);
    //cerr << s+1<<endl;
    for (m=n;m<=15;m++)
    {
        for (int cur=0;cur<(1<<m);cur++)
        {
            for (int i=1;i<=m;i++)
                if (cur&(1<<(i-1))) t[i] = '1';
                else t[i] = '0';
            t[m+1] = 0;
            if (check())
            {
                printf("%s\n",t+1);
                return ;
            }
        }
    }
    printf("Impossible\n");
}
}
bitset<2005> f[4005][55][2];
namespace s2{
char res[4005];
int len = 0;
void solve(int i,int tj,int tt,int tk)
{
    if (i==0) return ;
    for (int j=0;j<=n;j++)
        for (int t=0;t<2;t++)
        {
            
            int nj = 0;
            int nt = t;
            int dk = 0;
            if (nj==tj&&tt==nt&&tk>=dk&&f[i-1][j][t][tk-dk]) 
            {
                res[++len] = '1';
                solve(i-1,j,t,tk-dk);
                return ;
            }
            nj = min(j+1,n);
            nt = (nj==n)?1:t;
            dk = min(nj,n-1);
            if (nj==tj&&tt==nt&&tk>=dk&&f[i-1][j][t][tk-dk]) 
            {
                res[++len] = '0';
                solve(i-1,j,t,tk-dk);
                return ;
            }
        }
}
void work()
{
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);
    for (int i=0;i<2005;i++)
        for (int j=0;j<55;j++)
            for (int t=0;t<2;t++)
                f[i][j][t].reset();
    f[0][0][0][0] = 1;
    for (int i=1;i<=4000;i++)
    {
        for (int j=0;j<=n;j++)
            for (int t=0;t<2;t++)
            {
                int nj = min(j+1,n);
                int nt = (nj==n)?1:t;
                int dk = min(nj,n-1);
                f[i][nj][nt] |= f[i-1][j][t]<<dk;
                nj = 0;
                nt = t;
                dk = 0;
                f[i][nj][nt] |= f[i-1][j][t];
            }
        for (int j=0;j<=n;j++)
            if (f[i][j][1][k])
            {
                len = 0;
                solve(i,j,1,k);
                for (int i=len;i>=1;i--) printf("%c",res[i]);
                printf("\n");
                return ;
            }
    }
    //cerr << f[2][0][0].count() << endl;
    printf("Impossible\n");
}
}
namespace s3{
char res[4005];
int len = 0;
void solve(int i,int tj,int tt,int tk)
{
    if (i==0) return ;
    for (int j=0;j<=n;j++)
        for (int t=0;t<2;t++)
        {
            
            int nj = min(j+1,n);
            int nt = (nj==n)?1:t;
            int dk = (nj<n)?i:min(n-1,i);
            if (nj==tj&&tt==nt&&tk>=dk&&f[i-1][j][t][tk-dk]) 
            {
                res[++len] = '1';
                solve(i-1,j,t,tk-dk);
                return ;
            }
            nj = 0;
            nt = t;
            dk = (nj<n)?i:min(n-1,i);
            if (nj==tj&&tt==nt&&tk>=dk&&f[i-1][j][t][tk-dk]) 
            {
                res[++len] = '0';
                solve(i-1,j,t,tk-dk);
                return ;
            }
        }
}
void work()
{
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);
    for (int i=0;i<2005;i++)
        for (int j=0;j<55;j++)
            for (int t=0;t<2;t++)
                f[i][j][t].reset();
    f[0][0][0][0] = 1;
    for (int i=1;i<=4000;i++)
    {
        for (int j=0;j<=n;j++)
            for (int t=0;t<2;t++)
            {
                int nj = min(j+1,n);
                int nt = (nj==n)?1:t;
                int dk = (nj<n)?i:min(n-1,i);
                f[i][nj][nt] |= f[i-1][j][t]<<dk;
                nj = 0;
                nt = t;
                dk = (nj<n)?i:min(n-1,i);
                f[i][nj][nt] |= f[i-1][j][t]<<dk;
            }
        for (int j=0;j<=n;j++)
            if (f[i][j][1][k])
            {
                len = 0;
                solve(i,j,1,k);
                for (int i=1;i<=len;i++) printf("%c",res[i]);
                printf("\n");
                return ;
            }
    }
    //cerr << f[2][0][0].count() << endl;
    printf("Impossible\n");
}
}
namespace s4{
bitset<2005> f[805][55][55][2];
int p,q;
void solve(int i,int tc0,int tc1,int tt,int tk)
{
    if (i==0) return ;
    for (int c0=0;c0<=p+1;c0++)
        for (int c1=0;c1<=q+1;c1++)
        {
            for (int t=0;t<2;t++)
            {
                int nc0,nc1,nt,dk;
                nc0 = min(p+1,c0+1),nc1 = c1;
                nt = (nc0==p&&nc1>=q)?1:t;
                if (nc0>p)
                {
                    if (q) dk = i;
                    else dk = p-1;
                }
                else if (nc0==p)
                {
                    if (nc1<q) dk = i;
                    else dk = n-1;
                }
                else dk = nc0;
                if (nc0==tc0&&nc1==tc1&&nt==tt&&tk>=dk&&f[i-1][c0][c1][t][tk-dk])
                {
                    printf("0");
                    solve(i-1,c0,c1,t,tk-dk);
                    return ;
                }

                if (c0==0) nc0 = c0,nc1 = c1 + 1;
                else nc0 = 0,nc1 = 1;
                nt = (nc0==p&&nc1>=q)?1:t;
                if (nc0>p)
                {
                    if (q) dk = i;
                    else dk = p-1;
                }
                else if (nc0==p)
                {
                    if (nc1<q) dk = i;
                    else dk = n-1;
                }
                else dk = nc0;
                if (nc0==tc0&&nc1==tc1&&nt==tt&&tk>=dk&&f[i-1][c0][c1][t][tk-dk])
                {
                    printf("1");
                    solve(i-1,c0,c1,t,tk-dk);
                    return ;
                }
            }
        }
}
void work()
{
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);p = q = 0;
    for (int i=1;i<=n;i++)
        if (s[i]=='0') p ++;
        else q++;
    for (int i=0;i<805;i++)
        for (int c0=0;c0<55;c0++)
            for (int c1=0;c1<55;c1++)
                for (int t=0;t<2;t++)
                    f[i][c0][c1][t].reset();
    f[0][0][0][0][0] = 1;
    for (int i=1;i<=800;i++)
    {
        for (int c0=0;c0<=p+1;c0++)
            for (int c1=0;c1<=q+1;c1++)
            {
                for (int t=0;t<2;t++)
                {
                    int nc0,nc1,nt,dk;
                    nc0 = min(p+1,c0+1),nc1 = c1;
                    nt = (nc0==p&&nc1>=q)?1:t;
                    if (nc0>p)
                    {
                        if (q) dk = i;
                        else dk = p-1;
                    }
                    else if (nc0==p)
                    {
                        if (nc1<q) dk = i;
                        else dk = n-1;
                    }
                    else dk = nc0;
                    f[i][nc0][nc1][nt] |= f[i-1][c0][c1][t]<<dk;

                    if (c0==0) nc0 = c0,nc1 = c1 + 1;
                    else nc0 = 0,nc1 = 1;
                    nt = (nc0==p&&nc1>=q)?1:t;
                    if (nc0>p)
                    {
                        if (q) dk = i;
                        else dk = p-1;
                    }
                    else if (nc0==p)
                    {
                        if (nc1<q) dk = i;
                        else dk = n-1;
                    }
                    else dk = nc0;
                    f[i][nc0][nc1][nt] |= f[i-1][c0][c1][t]<<dk;
                }
            }
        for (int c0=0;c0<=p+1;c0++)
            for (int c1=0;c1<=q+1;c1++)
                if (f[i][c0][c1][1][k])
                {
                    solve(i,c0,c1,1,k);printf("\n");
                    return ;
                }
    }
    printf("Impossible\n");
}
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    scanf("%d%d",&c,&t);
    while (t--) 
    {
        if (c<=3) s1::work();
        else if (c<=6) s2::work();
        else if (c<=9) s3::work();
        else s4::work();
    }
    return 0;
}