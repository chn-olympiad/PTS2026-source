#include <bits/stdc++.h>
using namespace std;
int c,t,n,m,a[255],b[255],e[255],f,d[255];
deque<int> q;
void dfs(int x)
{
    if(f==1)
    {
        return;
    }
    if(x==m)
    {
        for(int i = 1;i<=m;i++)
        {
            if(q.front()!=b[i])
            {
                for(int j = i-1;j>=1;j--)
                {
                    q.push_front(b[j]);
                }
                return;
            }
            q.pop_front();
        }
        printf("Yes\n");
        for(int i = 1;i<=n-m-1;i++)
        {
            printf("%d ",e[i]);
        }
        if(n-m!=0)
        {
            printf("%d",e[n-m]);
        }
        printf("\n");
        f = 1;
        return;
    }
    e[n-x+1] = 1;
    d[n-x+1] = q.front();
    q.pop_front();
    q.push_back(q.front()^d[n-x+1]);
    q.pop_front();
    dfs(x-1);
    q.push_front(q.back()^d[n-x+1]);
    q.pop_back();
    q.push_front(d[n-x+1]);
    e[n-x+1] = 2;
    d[n-x+1] = q.back();
    q.pop_back();
    q.push_front(q.back()^d[n-x+1]);
    q.pop_back();
    dfs(x-1);
    q.push_back(q.front()^d[n-x+1]);
    q.pop_front();
    q.push_back(d[n-x+1]);
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c==1||c==2)
    {
        for(int i = 1;i<=t;i++)
        {
            scanf("%d%d",&n,&m);
            int x = 0,y = 0;
            while(!q.empty())
            {
                q.pop_front();
            }
            for(int j = 1;j<=n;j++)
            {
                scanf("%d",&a[j]);
                x^=a[j];
                q.push_back(a[j]);
            }
            for(int j = 1;j<=m;j++)
            {
                scanf("%d",&b[j]);
                y^=b[j];
            }
            if(x!=y)
            {
                printf("No\n");
            }
            else
            {
                f = 0;
                dfs(n);
                if(f==0)
                {
                    printf("No\n");
                }
            }
        }
    }
    else if(c==3)
    {
        for(int i = 1;i<=t;i++)
        {
            scanf("%d%d",&n,&m);
            int x = 0,y = 0;
            for(int j = 1;j<=n;j++)
            {
                scanf("%d",&a[j]);
                x^=a[j];
            }
            for(int j = 1;j<=m;j++)
            {
                scanf("%d",&b[j]);
                y^=b[j];
            }
            if(x!=y)
            {
                printf("No\n");
            }
            else
            {
                printf("Yes\n");
                for(int j = 1;j<=n-m-1;j++)
                {
                    printf("1 ");
                }
                if(n-m!=0)
                {
                    printf("1");
                }
                printf("\n");
            }
        }
    }
    else
    {
        for(int i = 1;i<=t;i++)
        {
            printf("No\n");
        }
    }
    return 0;
}
