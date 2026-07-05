#include <bits/stdc++.h>
using namespace std;
int n,m;
int a[260],b[260];

bool check()
{
    int temp=0,p=m,cnt=0;
    for (int i=n;i>=4;i--)
    {
        temp=temp^a[i];
        cnt++;
        //cout<<temp<<endl;
        if (temp==b[p] && cnt>=4 && cnt%2==0)
        {
            p--;
            temp=0;
        }
        if (p<4)
        {
            return true;
        }
    }
    return false;
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    scanf("%d%d",&c,&t);
    while (t--)
    {
        scanf("%d%d",&n,&m);
        for (int i=1;i<=n;i++)
        {
            scanf("%d",&a[i]);
        }
        for (int i=1;i<=m;i++)
        {
            scanf("%d",&b[i]);
        }
        if (check()==1)
        {
            printf("Yes\n");
            for (int i=1;i<=n-m;i++)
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
    fclose(stdin);
    fclose(stdout);
    return 0;
}
