#include <bits/stdc++.h>
#define int long long
using namespace std;
constexpr int maxn=250+14;
constexpr int maxm=3e3+14;
constexpr int mod=1e9+7;
constexpr int inf=LONG_LONG_MAX>>1;

int C,t;
int n,m;
int a[maxn],b[maxn];
int sum_a[maxn];
int sum_b[maxn];
int c[maxn<<2];
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%lld%lld",&C,&t);
    while(t--)
    {
        scanf("%lld%lld",&n,&m);
        for(int i=1; i<=n; ++i)
        {
            scanf("%lld",&a[i]);
            sum_a[i]=sum_a[i-1]^a[i];
        }
        for(int i=1; i<=m; ++i)
        {
            scanf("%lld",&b[i]);
            sum_b[i]=sum_b[i-1]^b[i];
        }
        if(m>n||sum_a[n]!=sum_b[n])
        {
            printf("No\n");
        }
        if(m==1)
        {
            if(b[1]==sum_a[n])
            {
                printf("No\n");
                continue;
            }
            printf("Yes\n");
            for(int i=1; i<=n-m; ++i)
            {
                printf("1 ");
            }
            printf("\n");
            continue;
        }

        int l=n-m;
        if(l==0)
        {
            bool o=1;
            for(int i=1; i<=n; ++i)
            {
                if(a[i]!=b[i])
                {
                    o=0;
                    break;
                }
            }
            if(o==1)
            {
                printf("Yes\n\n");
            }
            else
            {
                printf("No\n");
            }
            continue;
        }
        if(m==2)
        {
            bool o=1;
            for(int i=1; i<=n; ++i)
            {
                for(int j=i; j<=n; ++j)
                {
                    if((sum_a[j]^sum_a[i-1])==b[1])
                    {
                        int ll=i-1,rr=n-j;
                        while(ll>=2||rr>=2)
                        {
                            rr+=ll/2;
                            ll%=2;
                            ll+=rr/2;
                            rr%=2;
                        }
                        if(ll+rr!=1)
                        {
                            continue;
                        }
                        int len=r-l+1;

                        if(ll==1)
                        {
                            int lll=0,rrr=len;
                            while(lll>=2||rrr>=2)
                            {
                                rrr+=lll/2;
                                lll%=2;
                                lll+=rrr/2;
                                rrr%=2;
                            }
                            if(lll==1)
                            {
                                continue;
                            }
                            else
                            {
                                o=1;
                                printf("Yes\n");
                                ll=i-1,rr=n-j;
                                while(ll>=2||rr>=2)
                                {
                                    while(ll>=2)
                                    {
                                        printf("1 ");
                                        ll-=2;
                                        ++rr;
                                    }
                                    while(rr>=2)
                                    {
                                        printf("2 ");
                                        rr-=2;
                                        ++ll;
                                    }
                                }
                                lll=0,rrr=len;
                                while(lll>=2||rrr>=2)
                                {
                                    while(lll>=2)
                                    {
                                        printf("1 ");
                                        lll-=2;
                                        ++rrr;
                                    }
                                    while(rrr>=2)
                                    {
                                        printf("2 ");
                                        rrr-=2;
                                        ++lll;
                                    }
                                }
                                printf("\n");
                            }
                        }
                        else
                        {
                            int lll=len,rrr=0;
                            while(lll>=2||rrr>=2)
                            {
                                rrr+=lll/2;
                                lll%=2;
                                lll+=rrr/2;
                                rrr%=2;
                            }
                            if(lll==1)
                            {
                                continue;
                            }
                            else
                            {
                                o=1;
                                printf("Yes\n");
                                ll=i-1,rr=n-j;
                                while(ll>=2||rr>=2)
                                {
                                    while(ll>=2)
                                    {
                                        printf("1 ");
                                        ll-=2;
                                        ++rr;
                                    }
                                    while(rr>=2)
                                    {
                                        printf("2 ");
                                        rr-=2;
                                        ++ll;
                                    }
                                }
                                lll=0,rrr=len;
                                while(lll>=2||rrr>=2)
                                {
                                    while(lll>=2)
                                    {
                                        printf("1 ");
                                        lll-=2;
                                        ++rrr;
                                    }
                                    while(rrr>=2)
                                    {
                                        printf("2 ");
                                        rrr-=2;
                                        ++lll;
                                    }
                                }
                                printf("\n");
                            }
                        }
                    }
                }
            }
            if(o==0)
            {
                for(int i=1; i<=n; ++i)
                {
                    for(int j=i; j<=n; ++j)
                    {
                        if((sum_a[j]^sum_a[i-1])==b[2])
                        {
                            int ll=i-1,rr=n-j;
                            while(ll>=2||rr>=2)
                            {
                                rr+=ll/2;
                                ll%=2;
                                ll+=rr/2;
                                rr%=2;
                            }
                            if(ll+rr!=1)
                            {
                                continue;
                            }
                            int len=r-l+1;

                            if(ll==1)
                            {
                                int lll=len,rrr=0;
                                while(lll>=2||rrr>=2)
                                {
                                    rrr+=lll/2;
                                    lll%=2;
                                    lll+=rrr/2;
                                    rrr%=2;
                                }
                                if(lll==1)
                                {
                                    continue;
                                }
                                else
                                {
                                    o=1;
                                    printf("Yes\n");
                                    ll=i-1,rr=n-j;
                                    while(ll>=2||rr>=2)
                                    {
                                        while(ll>=2)
                                        {
                                            printf("1 ");
                                            ll-=2;
                                            ++rr;
                                        }
                                        while(rr>=2)
                                        {
                                            printf("2 ");
                                            rr-=2;
                                            ++ll;
                                        }
                                    }
                                    lll=0,rrr=len;
                                    while(lll>=2||rrr>=2)
                                    {
                                        while(lll>=2)
                                        {
                                            printf("1 ");
                                            lll-=2;
                                            ++rrr;
                                        }
                                        while(rrr>=2)
                                        {
                                            printf("2 ");
                                            rrr-=2;
                                            ++lll;
                                        }
                                    }
                                    printf("\n");
                                }
                            }
                            else
                            {
                                int lll=0,rrr=len;
                                while(lll>=2||rrr>=2)
                                {
                                    rrr+=lll/2;
                                    lll%=2;
                                    lll+=rrr/2;
                                    rrr%=2;
                                }
                                if(lll==1)
                                {
                                    continue;
                                }
                                else
                                {
                                    o=1;
                                    printf("Yes\n");
                                    ll=i-1,rr=n-j;
                                    while(ll>=2||rr>=2)
                                    {
                                        while(ll>=2)
                                        {
                                            printf("1 ");
                                            ll-=2;
                                            ++rr;
                                        }
                                        while(rr>=2)
                                        {
                                            printf("2 ");
                                            rr-=2;
                                            ++ll;
                                        }
                                    }
                                    lll=0,rrr=len;
                                    while(lll>=2||rrr>=2)
                                    {
                                        while(lll>=2)
                                        {
                                            printf("1 ");
                                            lll-=2;
                                            ++rrr;
                                        }
                                        while(rrr>=2)
                                        {
                                            printf("2 ");
                                            rrr-=2;
                                            ++lll;
                                        }
                                    }
                                    printf("\n");
                                }
                            }
                        }
                    }
                }

            }
            if(o==0)
            {
                printf("No\n");
            }
            continue;
        }
        if(l<=18)
        {
            int up=1<<l;
            bool o=0;
            for(int mask=0; mask<up; ++mask)
            {
                for(int i=1; i<=n; ++i)
                {
                    c[i+n]=a[i];
                }
                int L=n+1,R=n*2;
                for(int i=0; i<l; ++i)
                {
                    if(mask&(1<<i))
                    {
                        c[++R]=c[L]^c[L+1];
                        L+=2;
                    }
                    else
                    {
                        c[--L]=c[R]^c[R-1];
                        R-=2;
                    }
                }
                bool u=1;
                for(int i=1; i<=m; ++i)
                {
                    if(b[i]!=c[L+i-1])
                    {
                        u=0;
                        break;
                    }
                    //printf("%lld ",c[L+i-1]);
                }
                //printf("\n");
                if(u==1)
                {
                    o=1;
                    printf("Yes\n");
                    for(int i=0; i<l; ++i)
                    {
                        if(mask&(1<<i))
                        {
                            printf("1 ");
                        }
                        else
                        {
                            printf("2 ");
                        }
                    }
                    printf("\n");
                    break;
                }
            }
            if(o==0)
            {
                printf("No\n");
            }
            continue;
        }

    }

    return 0;
}

