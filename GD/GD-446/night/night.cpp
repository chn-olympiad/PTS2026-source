#include<bits/stdc++.h>
using namespace std;
const int maxn=255;
long long T,n,m,a[maxn],b[maxn],c[maxn],d[maxn];
deque<long long> f;
bool dfs(long long z)
{
    if(z>n-m)
    {
        int p=1;
        for(int i=1;i<=m;i++)
        {
            d[i]=f.front();
            f.pop_front();
        }
        for(int i=1;i<=m;i++)
        if(d[i]!=b[i])
        {
            p=0;
            break;
        }
        for(int i=1;i<=m;i++)f.push_back(d[i]);
        return p;
    }
    c[z]=1;
    long long x,y;
    x=f.front();
    f.pop_front();
    y=f.front();
    f.pop_front();
    f.push_back(x^y);
    if(dfs(z+1))return 1;
    f.pop_back();
    f.push_front(y);
    f.push_front(x);
    
    c[z]=2;
    x=f.back();
    f.pop_back();
    y=f.back();
    f.pop_back();
    f.push_front(x^y);
    if(dfs(z+1))return 1;
    f.pop_front();
    f.push_back(y);
    f.push_back(x);
    return 0;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>T;cin>>T;
    while(T--)
    {
        f.clear();
        cin>>n>>m;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            f.push_back(a[i]);
        }
        for(int i=1;i<=m;i++)cin>>b[i];
        if(dfs(1))
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<c[i]<<" ";
            cout<<"\n";
        }
        else cout<<"No\n";
    }
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

0 1
3 2
3 4 2
6 3
*/
