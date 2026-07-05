#include<bits/stdc++.h>

using namespace std;

list<int> a,b;
list<int> path;

bool dfs(int sz)
{
    if(sz==b.size())
    {
        for(auto it1=a.begin(),it2=b.begin(); it1!=a.end()&&it2!=b.end(); ++it1,++it2)
        {
            if((*it1)!=(*it2)) return 0;
        }
        cout<<"Yes\n";
        for(auto p:path) cout<<p<<" ";
        cout<<"\n";
        return 1;
    }
    int c=a.back();
    a.pop_back();
    int d=a.back();
    a.pop_back();
    path.push_back(2);
    a.push_front(c^d);

    bool tmp=dfs(sz-1);
    a.pop_front();
    a.push_back(d);
    a.push_back(c);
    path.pop_back();
    if(tmp) return 1;

    c=a.front();
    a.pop_front();
    d=a.front();
    a.pop_front();
    path.push_back(1);
    a.push_back(c^d);

    tmp=dfs(sz-1);

    a.pop_back();
    a.push_front(d);
    a.push_front(c);
    path.pop_back();
    return tmp;
}

void work()
{
    a.clear(),b.clear();
    int n,m;
    cin>>n>>m;
    for(int i=1; i<=n; i++)
    {
        int t;
        cin>>t;
        a.push_back(t);
    }
    for(int i=1; i<=m; i++)
    {
        int t;
        cin>>t;
        b.push_back(t);
    }
    int tmp=dfs(a.size());
    if(tmp) return;
    cout<<"No\n";
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--)
        work();
    return 0;
}
