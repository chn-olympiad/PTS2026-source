#include<bits/stdc++.h>
using namespace std;
const int maxn=505;
int c,t;
int n,m;
int a[maxn],b[maxn];
int sum=0;
deque<int>q;
int solve()
{
    for(int i=0;i<1<<(n-m);i++)
    {
        while(!q.empty())q.pop_back();
        for(int j=1;j<=n;j++)q.push_back(a[j]);
        for(int j=0;j<n-m;j++)
        {
            if(i&(1<<(j)))
            {
                int x=q.front();
                q.pop_front();
                x^=q.front();
                q.pop_front();
                q.push_back(x);
            }
            else
            {
                int x=q.back();
                q.pop_back();
                x^=q.back();
                q.pop_back();
                q.push_front(x);
            }
        }
        int fl=0;
        for(int j=1;j<=m;j++)
        {
            if(q.front()!=b[j])
            {
                fl=1;
                break;
            }
            q.pop_front();
        }
        if(fl==0)return i;
    }
    if(n==m)
    {
        int fl=0;
        for(int i=1;i<=n;i++)if(a[i]!=b[i])fl=1;
        if(fl==0)return 0;
    }
    return -1;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        scanf("%d%d",&n,&m);
        sum=0;
        for(int i=1;i<=n;i++)scanf("%d",a+i),sum^=a[i];
        for(int i=1;i<=m;i++)scanf("%d",b+i),sum^=b[i];
        
        if(sum!=0){printf("No\n");continue;}
        if(c<=2)
        {
            int p=solve();
            if(p==-1)printf("No\n");
            else{
                printf("Yes\n");
                for(int i=0;i<n-m;i++)
                if(p&(1<<i))printf("1 ");
                else printf("2 ");
                printf("\n");
            }
        }
        if(c==3)
        {
            printf("Yes\n");
            for(int i=1;i<n;i++)printf("1 ");
            cout<<"\n";
        }
    }
    return 0;
}