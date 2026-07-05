#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=17;
int c,T,n,m;
ll a[maxn],b[maxn];
deque<int> xq;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        bool ff=0;
        scanf("%d%d",&n,&m);
        for(int i=1; i<=n; ++i)
            scanf("%lld",&a[i]);
        for(int i=1; i<=m; ++i)
            scanf("%lld",&b[i]);
        int q=n-m;
        if(c==3)
        {
            for(int i=1;i<=n;++i)
                b[1]^=a[i];
            if(b[1]==0)
            {
                printf("Yes\n");
                for(int i=1; i<=q ;++i)
                    printf("1 ");
                printf("\n");
            }
            else
            {
                printf("No\n");
            }
            continue;
        }
        if(q==0)
        {
            for(int i=1; i<=n; ++i)
                if(a[i]!=b[i])
                {
                    ff=1;
                    break;
                }
            if(ff)
                printf("No\n");
            else
                printf("Yes\n\n");
            continue;
        }
        for(int k=0; k<(1<<q); ++k)
        {
            xq.clear();
            int ask=k;
            for(int i=1; i<=n; ++i)
                xq.push_back(a[i]);
            for(int i=1; i<=q; ++i)
            {
                if(ask%2)
                {
                    int o=xq.front();
                    xq.pop_front();
                    int p=xq.front();
                    xq.pop_front();
                    xq.push_back(o^p);
                }
                else
                {
                    int o=xq.back();
                    xq.pop_back();
                    int p=xq.back();
                    xq.pop_back();
                    xq.push_front(o^p);
                }
                ask/=2;
            }
            bool f=1;
            for(int i=1; i<=m; ++i)
            {
                int now=xq.front();
                if(now!=b[i])
                {
                    f=0;
                    break;
                }
                xq.pop_front();
            }
            if(f)
            {
                printf("Yes\n");
                ask=k;
                for(int i=1; i<=q; ++i)
                {
                    printf("%d ",2-ask%2);
                    ask/=2;
                }
                printf("\n");
                ff=1;
                break;
            }
        }
        if(ff==0)
            printf("No\n");
    }
}
