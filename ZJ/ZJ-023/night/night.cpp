#include<bits/stdc++.h>
using namespace std;
const int N=100010;
int c,T;
int n,m;
int a[N],b[N];
int now[N];
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        if(c<=2)
        {
            bool ansf=0;
            for(int s=0;s<(1<<(n-m))&&!ansf;s++)
            {
                for(int i=1;i<=n;i++) now[i]=a[i];
                for(int i=1;i<=n-m;i++)
                {
                    int len=n-i+1;
                    if(s>>(i-1)&1)
                    {
                        now[0]=now[len-1]^now[len],now[len]=now[len-1]=0;
                        for(int j=len-1;j>=1;j--) swap(now[j],now[j-1]);
                    }
                    else
                    {
                        now[len+1]=now[1]^now[2],now[1]=now[2]=0;
                        for(int j=1;j<len;j++) swap(now[j],now[j+2]);
                    }
                }
                bool f=1;
                for(int i=1;i<=m;i++) if(now[i]!=b[i]) f=0;
                if(f)
                {
                    printf("Yes\n"),ansf=1;
                    for(int i=1;i<=n-m;i++) printf("%d ",(s>>(i-1)&1)+1);
                    printf("\n");
                }
            }
            if(!ansf) printf("No\n");
        }
        else
        {
            int sa=0,sb=0;
            for(int i=1;i<=n;i++) sa^=a[i];
            for(int i=1;i<=m;i++) sb^=b[i];
            if(sa==sb)
            {
                printf("Yes\n");
                for(int i=1;i<=n-m;i++) printf("1 ");
                printf("\n");
            }
            else printf("No\n");
        }
    }
}