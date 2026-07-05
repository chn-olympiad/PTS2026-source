#include<bits/stdc++.h>
using namespace std;
int n,m,a[250],b[250],ans[250],tot;
deque<int>q;
mt19937 rd(20160409);
uniform_int_distribution<>dis(0,1);
void dfs(int cnt)
{
    if(cnt==n-m+1)
    {
        for(int i=0;i<m;i++)if(q[i]!=b[i+1])return;
        throw "AC!";
    }
    if(dis(rd))
    {
        int x=q[0],y=q[1];
        q.pop_front(),q.pop_front(),q.push_back(x^y),ans[cnt]=1;
        dfs(cnt+1);
        q.push_front(y),q.push_front(x),q.pop_back();
        x=q.back(),q.pop_back(),y=q.back(),q.pop_back(),ans[cnt]=2;
        q.push_front(x^y);
        dfs(cnt+1);
        q.push_back(y),q.push_back(x),q.pop_front();
    }
    else
    {
        int x=0,y=0;
        x=q.back(),q.pop_back(),y=q.back(),q.pop_back(),ans[cnt]=2;
        q.push_front(x^y);
        dfs(cnt+1);
        q.push_back(y),q.push_back(x),q.pop_front();
        x=q[0],y=q[1];
        q.pop_front(),q.pop_front(),q.push_back(x^y),ans[cnt]=1;
        dfs(cnt+1);
        q.push_front(y),q.push_front(x),q.pop_back();
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int C,T;
    cin>>C>>T;
    while(T--&&cin>>n>>m)
    {
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        q.clear();
        for(int i=1;i<=n;i++)q.push_back(a[i]);
        try{dfs(1);}
        catch(...)
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
            cout<<'\n';
            continue;
        }
        cout<<"No\n";
    }
    return 0;
}
/*
g++ night.cpp -o night -std=gnu++14 -O2 -static
night.exe

*/