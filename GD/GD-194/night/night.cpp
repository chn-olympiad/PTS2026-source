#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[100001],b[100001],op[100001];
deque<int>q;
bool flag;
void dfs(int st)
{
    if(flag)return;
    if(st==n-m)
    {
        int cnt=0;
        for(int i:q)if(i!=b[++cnt])goto nxt;
        flag=1;
        puts("Yes");
        for(int i=1;i<=n-m;i++)printf("%d ",op[i]);
        puts("");
        nxt:return;
    }
    op[st+1]=1;
    int a=q.front();
    q.pop_front();
    int b=q.front();
    q.pop_front();
    q.push_back(a^b);
    dfs(st+1);
    q.pop_back();
    q.push_front(b);
    q.push_front(a);
    if(flag)return;
    op[st+1]=2;
    a=q.back();
    q.pop_back();
    b=q.back();
    q.pop_back();
    q.push_front(a^b);
    dfs(st+1);
    q.pop_front();
    q.push_back(b);
    q.push_back(a);
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--)
    {
        scanf("%d%d",&n,&m);
        q.clear();
        for(int i=1;i<=n;i++)
        {
            scanf("%d",&a[i]);
            q.push_back(a[i]);
        }
        for(int i=1;i<=m;i++)scanf("%d",&b[i]);
        if(m==1)
        {
            int res=0;
            for(int i=1;i<=n;i++)res^=a[i];
            if(res==b[1])
            {
                puts("Yes");
                for(int i=1;i<=n-m;i++)printf("1 ");
                puts("");
            }
            else puts("No");
            continue;
        }
        flag=0;
        dfs(0);
        if(!flag)puts("No");
    }
    return 0;
}