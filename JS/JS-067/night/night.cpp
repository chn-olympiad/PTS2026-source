#include<bits/stdc++.h>
using namespace std;

int C,T;
int n,m;
int a[300],b[300];
int k[300];

bool check()
{
    deque<int> dq;
    for(int i=1;i<=n;i++)
    {
        dq.push_back(a[i]);
    }
    int x,y;
    for(int i=1;i<=n-m;i++)
    {
        if(k[i]==1)
        {
            x=dq.front();dq.pop_front();
            y=dq.front();dq.pop_front();
            dq.push_back(x^y);
        }
        else
        {
            x=dq.back();dq.pop_back();
            y=dq.back();dq.pop_back();
            dq.push_front(x^y);
        }
    }
    for(int i=1;i<=m;i++)
    {
        if(dq.front()!=b[i])return 0;
        dq.pop_front();
    }
    return 1;
}

bool dfs(int dep)
{
    if(dep==0)
    {
        if(check())
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<k[i]<<" ";
            cout<<endl;
            return 1;
        }
        else return 0;
    }
    k[dep]=1;
    if(dfs(dep-1))return 1;
    k[dep]=2;
    if(dfs(dep-1))return 1;
    return 0;
}

int main()
{
    ios::sync_with_stdio(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
        }
        for(int i=1;i<=m;i++)
        {
            cin>>b[i];
        }
        if(C<=2)
        {
            if(!dfs(n-m))
            {
                cout<<"No\n";
            }
        }
        else if(C==3)
        {
            int sum=0;
            for(int i=1;i<=n;i++)sum^=a[i];
            if(b[1]==sum)
            {
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<1<<" ";
                cout<<endl;
            }
            else cout<<"No\n";
        }
        else
        {
            cout<<"No\n";
        }
    }


    return  0;
}
