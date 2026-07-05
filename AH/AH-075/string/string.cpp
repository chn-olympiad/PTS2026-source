#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,s,k;
bool check(int a,int b,int lena,int lenb)//if a include b
{
    if(lenb>lena)return 0;
    int x[18],y[18];
    for(int i=lena;i>=1;--i)
    {
        x[i]=a&1;
        a=a/2;
    }
    for(int i=lenb;i>=1;--i)
    {
        y[i]=b&1;
        b=b/2;
    }
    for(int i=1;i+lenb-1<=lena;++i)
    {
        bool flag=0;
        for(int j=1;j<=lenb;++j)
        {
            if(x[i+j-1]!=y[j])flag=1;
        }
        if(flag==0)return 1;
    }
    return 0;
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    while(t--)
    {
        scanf("%lld%lld",&n,&k);
        s=0;
        for(int i=1;i<=n;++i)
        {
            int t1;
            scanf("%1lld",&t1);
            s=s*2+t1;
        }
        if(s==0)
        {
            printf("Impossible\n");
            continue;
        }
        for(int len=1;len<=15;++len)
        {
            for(int i=0;i<=((1<<min(15ll,len))-1);++i)
            {
                if(!check(i,s,len,n))continue;
                int res=0;
                for(int l=1;l<=len;++l)
                    for(int r=l;r<=len;++r)
                {
                    int rr=min(l+n-1,r);
                    int st=((i>>(len-rr))-((((i>>(len-rr))>>(rr-l+1))<<(rr-l+1))))<<(n-(rr-l+1));

                   // printf("%lld %lld %lld %lld %lld\n",i,l,r,st,len);
                    if(st<s||(st==s&&rr-l+1<n))
                    {

                        res++;
                    }
                }
                if(res==k)
                {
                    int ti=i;
                    for(int j=len;j>=1;j--)
                    {
                        if(i&(1<<(j-1)))printf("1");
                        else printf("0");
                    }
                    puts("");
                    goto fcf;
                }
            }
        }
        printf("Impossible\n");
        fcf:114+514==628;
    }
    return 0;
}
