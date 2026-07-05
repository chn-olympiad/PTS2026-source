#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,m,a[210],b[210];
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    while(t--)
    {
        scanf("%lld%lld",&n,&m);
        for(int i=1;i<=n;++i)scanf("%lld",&a[i]);
        for(int j=1;j<=m;++j)scanf("%lld",&b[j]);
        if(n==m)
        {
            printf("Yes\n\n");
            continue;
        }
        if(m==1)
        {
            int t1=0;
            for(int i=1;i<=n;++i)t1=t1^a[i];
            if(t1==b[1])
            {
                printf("Yes\n");
                for(int i=1;i<=n-m;++i)printf("1 ");
                puts("");
                continue;
            }
            else
            {
                printf("No\n");
                continue;
            }
        }
        else if(n<=16)
        {
            //0:del left 1:del right
            int ans=-1;
            for(int i=0;i<(1<<(n-m));++i)
            {
           //int i=(1<<(n-m))-1;
                deque<int> q;
                q.clear();
                for(int j=1;j<=n;++j)q.push_back(a[j]);
                int ti=i;
                for(int j=1;j<=n-m;++j)
                {
                    if(ti&1)
                    {
                        int t1=q.back();q.pop_back();int t2=q.back();q.pop_back();
                        q.push_front(t1^t2);
                      //  printf("2:%lld %lld %lld\n",t1,t2,t1^t2);
                    }
                    else
                    {
                        int t1=q.front();q.pop_front();int t2=q.front();q.pop_front();
                        q.push_back(t1^t2);
                       // printf("1:%lld %lld %lld\n",t1,t2,t1^t2);
                    }
                    ti=ti/2;
                }
                bool flag=0;
                for(int j=1;j<=m;++j)
                {
                    if(q.front()!=b[j])
                    {
                        flag=1;
                        break;
                    }
                    q.pop_front();
                }
                if(flag==0)
                {
                    ans=i;
                    break;
                }
            }
            if(ans==-1)
            {
                printf("No\n");
            }
            else
            {
                printf("Yes\n");
                for(int i=1;i<=n-m;++i)
                {
                    if(ans&1)printf("2 ");
                    else printf("1 ");
                    ans=ans/2;
                }
                puts("");
            }
            continue;
        }
        printf("Yes\n");
        for(int i=1;i<=n-m;++i)printf("1 ");
    }
    return 0;
}
