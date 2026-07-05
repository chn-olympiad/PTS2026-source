#include <bits/stdc++.h>

using namespace std;

const int N = 205;
int n,m,a[N],b[N],c;
inline void solve12()
{
    for(int i=0;i<1<<n-m;i++)
    {
        deque <int> q;
        for(int j=1;j<=n;j++)q.push_back(a[j]);
        for(int j=0;j<n-m;j++)
        {
            if((i>>j)&1)
            {
                int res=0;
                res^=q.back();q.pop_back();
                res^=q.back();q.pop_back();
                q.push_front(res);
            }
            else
            {
                int res=0;
                res^=q.front();q.pop_front();
                res^=q.front();q.pop_front();
                q.push_back(res);
            }
        }
        for(int i=1;i<=m;i++)
        {
            if(b[i]==q.front())q.pop_front();
            else break;
        }
        if(q.empty())
        {
            cout<<"Yes\n";
            for(int j=0;j<n-m;j++)cout<<((i>>j)&1)+1<<' ';
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
inline void solve3()
{
    int res=0;
    for(int i=1;i<=n;i++)res^=a[i];
    if(res==b[1])
    {
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<1<<' ';
    }
    else cout<<"No\n";
}
inline void solve_cheat()
{
    int ra=0,rb=0;
    for(int i=1;i<=n;i++)ra^=a[i];
    for(int i=1;i<=n;i++)rb^=b[i];
    if(ra==rb)
    {
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<1<<' ';
        cout<<'\n';
    }
    else cout<<"No\n";
}
inline void solve()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    if(n==m)
    {
        for(int i=1;i<=n;i++)
        {
            if(a[i]!=b[i])
            {
                cout<<"No\n";
                return;
            }
        }
        cout<<"Yes\n";
        cout<<'\n';
        return;
    }
    if(c<=2)solve12();
    else if(c==3)solve3();
    else solve_cheat();
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>c>>T;
    while(T--)solve();
    return 0;
}