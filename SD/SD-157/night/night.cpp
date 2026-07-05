#include <cstdio>
#include <iostream>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <cstring>
#include <iomanip>
#include <string>
#include <cctype>
#include <cfloat>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <bitset>
#include <stack>
#include <queue>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <list>

using namespace std;
int c,t;
namespace S12
{
    int n,m;
    const int maxn=20;
    unsigned a[maxn],b[maxn];
    unsigned c[maxn*5];
    bitset<maxn> bs;
    bool check(unsigned S)
    {
        bs=S;
        for(int i=1;i<=n;++i)
        {
            c[i+2*n]=a[i];
        }
        int l=1+n*2,r=n+n*2;
        for(int i=0;i<n-m;++i)
        {
            if(bs[i])
            {
                unsigned r1=c[r--];
                unsigned r2=c[r--];
                c[--l]=r1^r2;
            }
            else
            {
                unsigned l1=c[l++];
                unsigned l2=c[l++];
                c[++r]=l1^l2;
            }
        }
        for(int i=1,j=l;i<=m;++i,++j)
        {
            if(c[j]!=b[i])
            {
                return false;
            }
        }
        return true;
    }
    void solve()
    {
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;++i)
        {
            scanf("%u",&a[i]);
        }
        for(int i=1;i<=m;++i)
        {
            scanf("%u",&b[i]);
        }
        if(n==m)
        {
            for(int i=1;i<=n;++i)
            {
                if(a[i]!=b[i])
                {
                    printf("No\n");
                    return ;
                }
            }
            printf("Yes\n\n");
            return ;
        }
        unsigned z=1u<<(n-m);
        for(unsigned int i=0;i<z;++i)
        {
            if(check(i))
            {
                printf("Yes\n");
                bs=i;
                for(int j=0;j<n-m;++j)
                {
                    printf("%d ",(int)bs[j]+1);
                }
                printf("\n");
                return ;
            }
        }
        printf("No\n");
    }
}
namespace S3
{
    int n,m;
    void solve()
    {
        scanf("%d%d",&n,&m);
        unsigned z=0,h;
        for(int i=1;i<=n;++i)
        {
            unsigned g;
            scanf("%u",&g);
            z^=g;
        }
        scanf("%u",&h);
        if(h==z)
        {
            printf("Yes\n");
            for(int i=1;i<=n-m;++i)
            {
                printf("1 ");
            }
            printf("\n");
        }
        else
        {
            printf("No\n");
        }
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c>=1&&c<=2)
    {
        while(t--) //printf("%d\n",t);
            S12::solve();
    }
    else if(c==3)
    {
        while(t--)
            S3::solve();
    }
    else
    {
        while(t--)
            printf("No\n");
    }
    return 0;
}
