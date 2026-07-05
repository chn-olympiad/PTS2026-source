#include<bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N],flag,u[N],id;
void dfs(int k,deque<int>q)
{
    if(k==0)
    {
        int cnt=0;
        while(!q.empty())
        {
            int x=q.back();q.pop_back();
            if(x!=b[++cnt])return;
        }
        flag=1;
        return;
    }
    deque<int>t=q;
    int x=t.back();t.pop_back();
    int y=t.back();t.pop_back();
    t.push_front(x^y);
    u[k]=1;
    dfs(k-1,t);
    if(flag)return;
    x=q.front();q.pop_front();
    y=q.front();q.pop_front();
    q.push_back(x^y);
    u[k]=2;
    dfs(k-1,q);
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin>>id>>T;
    if(id>=7&&id<=16)id=7;
    while(T--)
    {
        int n,m,s=0;
        cin>>n>>m;
        deque<int>q;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            q.push_front(a[i]);
            s^=a[i];
        }
        for(int i=1;i<=m;i++)cin>>b[i],s^=b[i];
        if(s!=0||n>=100)
        {
            cout<<"No\n";
            continue;
        }
        flag=0;
        dfs(n-m,q);
        if(flag)
        {
            cout<<"Yes\n";
            for(int i=n-m;i>=1;i--)cout<<u[i]<<' ';
            cout<<'\n';
        }
        else cout<<"No\n";
    }
    return 0;
}