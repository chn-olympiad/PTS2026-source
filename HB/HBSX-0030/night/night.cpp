#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=305;
int a[N],b[N],c[N],op[N],ans[N];
int n,m,flag;
bool check()
{
    list<int>q;
    for(int i=1;i<=n;i++)q.push_back(a[i]);
    for(int i=1;i<=n-m;i++)
    {
        if(op[i]==1)
        {
            int num1=q.front();
            q.pop_front();
            int num2=q.front();
            q.pop_front();
            q.push_back(num1^num2);
        }
        else
        {
            int num1=q.back();
            q.pop_back();
            int num2=q.back();
            q.pop_back();
            q.push_front(num1^num2);
        }
    }
    int now=0;
    while(!q.empty())c[++now]=q.front(),q.pop_front();
    for(int i=1;i<=m;i++)
        if(c[i]!=b[i])return 0;
    for(int i=1;i<=n-m;i++)ans[i]=op[i];
    return 1;
}
void dfs(int x)
{
    if(x==n-m)
    {
        flag|=check();
        return;
    }
    op[x+1]=1;
    dfs(x+1);
    op[x+1]=2;
    dfs(x+1);
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--)
    {
        int sum1=0,sum2=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i],sum1^=a[i];
        for(int i=1;i<=m;i++)cin>>b[i],sum2^=b[i];
        if(sum1!=sum2)
        {
            cout<<"No\n";
            continue;
        }
        if(m==1)
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<"1 ";
            cout<<'\n';
            continue;
        }
        for(int i=1;i<=n-m;i++)op[i]=ans[i]=0;
        flag=0;
        dfs(0);
        if(flag)
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<ans[i]<<' ';
            cout<<'\n';
        }
        else cout<<"No\n";
    }
    return 0;
}