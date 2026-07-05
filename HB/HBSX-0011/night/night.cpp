#include <bits/stdc++.h>
using namespace std;
int c,t,n,m,a[300],b[300],op[300],sa[300],ha[300],flag=0;
bool check()
{
    deque<int>q;
    for(int i=1;i<=n;i++)q.push_back(a[i]);
    for(int i=1;i<=n-m;i++)
        {
        if(op[i]==1)
            {
            int x=q.front();
            q.pop_front();
            x^=q.front();
            q.pop_front();
            q.push_back(x);
            }
        else if(op[i]==2)
            {
            int x=q.back();
            q.pop_back();
            x^=q.back();
            q.pop_back();
            q.push_front(x);
            }
        }
    for(int i=1;i<=m;i++)
        if(q.front()!=b[i])return 0;
        else q.pop_front();
    return 1;
}

void dfs(int x)
{
    if(flag)return;
    if(x==n-m+1)
       {
       if(check())
           {
           flag=1;
           printf("Yes\n");
           for(int i=1;i<=n-m;i++)printf("%d ",op[i]);
           printf("\n");
           }
        return;
       }
    op[x]=1,dfs(x+1);
    op[x]=2,dfs(x+1);
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--)
        {
        scanf("%d%d",&n,&m);
        int xa=0,xb=0;
        for(int i=1;i<=n;i++)scanf("%d",&a[i]),xa^=a[i];
        for(int i=1;i<=m;i++)scanf("%d",&b[i]),xb^=b[i];
        if(xa!=xb)printf("No\n");
        else if(m==1)
            {
            printf("Yes\n");
            for(int i=1;i<=n;i++)printf("1 ");
            printf("\n");
            }
        else if(n<=16)
            {
            flag=0,dfs(1);
            if(!flag)printf("No\n");
            }
        else if(m==2)
            {
            sa[1]=a[1],ha[n]=a[n];
            for(int i=1;i<=n;i++)sa[i]=sa[i-1]^a[i];
            for(int i=n;i>=1;i--)ha[i]=ha[i+1]^a[i];
            int ansl=-1,ansr=-1;
            for(int i=1;i<=n;i++)
                for(int j=i+2;j<=n;j++)
                    {
                        int ti=i,tj=j;
                        j=n-j+1;
                        while((i>=2||j>=2)&&i>0&&j>0)i--,j--;
                        if(i&&j){i=ti,j=tj;continue;}
                        int lv=b[1],rv=b[2];
                        if(i==0)swap(i,j),swap(lv,rv);
                        if(j>=3)j%=3;
                        if(j==0){i=ti,j=tj;continue;}
                        ansl=ti,ansr=tj,i=ti,j=tj;
                    }
            if(ansl==0)printf("No\n");
            else
                {
                printf("Yes\n");
                for(int i=1;i<=n;i++)printf("1 ");
                printf("\n");
                }
            }
        else printf("No\n");
        }
    return 0;
}
