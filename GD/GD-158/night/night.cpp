#include<bits/stdc++.h>
using namespace std;
const int N=257;
int c,T,n,m,a[N],b[N],sum,ans[N];
pair<int,int> ans1[N];
bool bz;
deque<int> q;
bool check()
{
    stack<int> temp;
    int i=1;
    while(!q.empty())
    {
        if(q.front()!=b[i]) break;
        temp.push(q.front());
        q.pop_front();
        i++;
    }
    while(!temp.empty()) q.push_front(temp.top()),temp.pop();
    if(i==m+1) return true;
    return false;
}
void dfs(int d)
{
    if(bz) return;
    if(d==m)
    {
        if(check())
        {
            bz=1;
            printf("Yes\n");
            for(int i=1;i<=n-d;i++) printf("%d ",ans[i]);
            printf("\n");
        }
        return;
    }
    int x,y;
    ans[n-d+1]=1;
    x=q.front();
    q.pop_front();
    y=q.front();
    q.pop_front();
    q.push_back(x^y);
    dfs(d-1);
    q.pop_back();
    q.push_front(y);
    q.push_front(x);
    x=q.back();
    q.pop_back();
    y=q.back();
    q.pop_back();
    q.push_front(x^y);
    ans[n-d+1]=2;
    dfs(d-1);
    q.pop_front();
    q.push_back(y);
    q.push_back(x);
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> c >> T;
    int i,j,k;
    while(T--)
    {
        cin >> n >> m;
        for(i=1;i<=n;i++)
        {
            scanf("%d",&a[i]);
            sum^=a[i];
        }
        for(i=1;i<=m;i++) scanf("%d",&b[i]);
        if(m==1)
        {
            if(sum==1)
            {
                cout << "Yes" << endl;
                for(i=1;i<=n-1;i++) printf("1 ");
                printf("\n");
            }
            else printf("No\n");
            continue;
        }
        while(!q.empty()) q.pop_front();
        for(i=1;i<=n;i++) q.push_back(a[i]);
        bz=0;
        dfs(n);
        if(!bz) printf("No\n");
    }
    return 0;
}