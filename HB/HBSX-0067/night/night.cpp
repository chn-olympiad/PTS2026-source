#include <bits/stdc++.h>
using namespace std;
const int N=255;

int c,T,n,m,a[N],b[N],ans[N];

int main( void )
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        scanf("%d%d",&n,&m);
        n-=3;m-=3;
        for(int i=1;i<=3;i++)
            scanf("%d",&c);
        for(int i=1;i<=n;i++)
        {
            scanf("%d",&a[i]);
            a[i]^=a[i-1];
        }
        for(int i=1;i<=3;i++)
            scanf("%d",&c);
        for(int i=1;i<=m;i++)
            scanf("%d",&b[i]);
        
        int lst=1,f=1;
        for(int i=1;i<=m;i++)
        {
            int j;
            for(j=lst;j<=n && (a[j]^a[lst-1])!=b[i];j+=3);
            if(j>n)
            {
                f=0;
                break;
            }
            ans[i]=j-lst+1;
            lst=j+1;
        }
        if(!f)
            printf("No\n");
        else
        {
            printf("Yes\n");
            for(int i=m;i>=1;i--)
            {
                for(int j=4;j<=ans[i];j+=3)
                    printf("2 2 1 ");
                putchar('\n');
            }
        }
    }

    return 0;
}