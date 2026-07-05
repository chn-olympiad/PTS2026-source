#include <bits/stdc++.h>
using namespace std;
const int maxn=300;
int cid,tc,n,m,a[maxn],b[maxn];
int q[maxn],l,r,tmp[maxn];
inline int read()
{
    int x=0,f=1;char ch=getchar();
    while(ch<'0' || ch>'9')
    {
        if(ch=='-')f=-f;
        ch=getchar();
    }
    while(ch>='0' && ch<='9')x=x*10+ch-'0',ch=getchar();
    return x*f;
}
inline void write(int x)
{
    if(x>=10)write(x/10);
    putchar(x%10+'0');
}
inline void Sub1()
{
    int len=n-m;
    for(int st=0;st<(1<<len);st++)
    {
        l=1,r=n;for(int i=1;i<=n;i++)q[i]=a[i];
        for(int i=1;i<=len;i++)
        {
            tmp[i]=(st>>(i-1))&1;
            if(tmp[i]==0)
            {
                int val=q[l]^q[l+1];
                q[++r]=val;l+=2;
            }
            else
            {
                int val=q[r]^q[r-1];
                q[--l]=val;r-=2;
            }
        }
        int fl=1;for(int i=l;i<=r;i++)fl&=(q[i]==b[i-l+1]);
        if(fl)
        {
            puts("Yes");
            for(int i=1;i<=len;i++)printf("%d ",tmp[i]+1);
            puts("");return;
        }
    }
    puts("No");
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cid=read();tc=read();
    while(tc--)
    {
        n=read();m=read();
        for(int i=1;i<=n;i++)a[i]=read();
        for(int i=1;i<=m;i++)b[i]=read();
        if(m==1)
        {
            int all=0;
            for(int i=1;i<=n;i++)all^=a[i];
            if(all!=b[1])puts("No");
            else
            {
                puts("Yes");
                for(int i=1;i<=n-1;i++)printf("1 ");
                puts("");
            }
            continue;
        }
        if(n<=16){Sub1();continue;}

    }
    return 0;
}
