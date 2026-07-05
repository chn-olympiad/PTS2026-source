#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t;
int n,m;
int a[300],b[300];
int fl=0;
int f[300];
deque<int> q;
inline void dfs(int k)
{
    if(k>n-m)
    {
        for(register int i=1;i<=n;i++) q.push_back(a[i]);
        for(register int i=1;i<=n-m;i++)
        {
            if(f[i]==1)
            {
                int x=q.front();q.pop_front();
                int y=q.front();q.pop_front();
                q.push_back(x^y);
            }
            else
            {
                int x=q.back();q.pop_back();
                int y=q.back();q.pop_back();
                q.push_front(x^y);
            }
        }
        int ff=1;
        for(register int i=1;i<=m;i++)
        {
            int x=q.front();
            if(x!=b[i]){ff=0;break;}
            q.pop_front();
        }
        while(!q.empty()) q.pop_front();
        if(ff){puts("Yes");for(register int i=1;i<=n-m;i++) printf("%d ",f[i]);puts(""),fl=1;}
        return;
    }
    f[k]=1,dfs(k+1);if(fl) return;f[k]=2,dfs(k+1);if(fl) return;f[k]=0;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--)
    {
        scanf("%d%d",&n,&m);
        for(register int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(register int i=1;i<=m;i++) scanf("%d",&b[i]);
        if(c<=2){fl=0,dfs(1);if(!fl) puts("No");continue;}
        if(m==1)
        {
            int sum=0;
            for(register int i=1;i<=n;i++) sum^=a[i];
            if(sum==b[1]){puts("Yes");for(register int i=1;i<=n-1;i++) printf("%d ",1);puts("");}
            else puts("No");
        }
        else puts("No");
    }
    return 0;
}