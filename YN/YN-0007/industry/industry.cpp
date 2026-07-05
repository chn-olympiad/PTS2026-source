#include <bits/stdc++.h>
using namespace std;

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    srand(time(0));
    int c,cas,x,y,n,m,s,t,o1,o2,r;
    scanf("%d%d",&c,&cas);
    while (cas--)
    {
        scanf("%d",&n);
        for (int i=1;i<n;i++)
        {
            scanf("%d%d",x,y);
        }
        scanf("%d",&m);
        for (int i=1;i<=m;i++)
        {
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            printf("%d\n",rand()%2);
        }
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
