#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(),x.end()
#define sz(x) ((int)x.size())
#define pb emplace_back
using namespace std;
const int N=260;
int n,m,a[N],b[N];
namespace sub1{
    int opt[N];
    bool ck(int p)
    {
        deque<int> s;
        for(int i=1;i<=n;i++) s.pb(a[i]);
        for(int i=1;i<=p;i++)
        {
            if(opt[i]==1)
            {
                int x1=s.front();
                s.pop_front();
                int x2=s.front();
                s.pop_front();
                s.pb(x1^x2);
            }
            else{
                int x1=s.back();
                s.pop_back();
                int x2=s.back();
                s.pop_back();
                s.push_front(x1^x2);
            }
        }
        for(int i=0;i<m;i++) if(s[i]!=b[i+1]) return 0;
        return 1;
    }
    void solve()
    {
        int p=n-m;
        for(int i=0;i<(1<<p);i++)
        {
            for(int j=0;j<p;j++)
            {
                if(i>>j&1) opt[j+1]=2;
                else opt[j+1]=1;
            }
            if(ck(p))
            {
                cout<<"Yes\n";
                for(int i=1;i<=p;i++) cout<<opt[i]<<" ";
                cout<<"\n";
                return;
            }
        }
        cout<<"No\n";
        return ;
    }
    
}
namespace sub2{
    void solve()
    {
        for(int i=1;i<=n;i++)
        {
            int s=0;
            for(int j=i;j<=n;j++)
            {
                s^=a[j];
                if(s==b[1]||s==b[2])
                {
                    cout<<"Yes\n";
                    for(int i=1;i<=n-m;i++) cout<<1<<' ';
                    cout<<"\n";
                    return;
                }
            }
        }
        cout<<"No\n";
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        int s=0;
        for(int i=1;i<=n;i++) s^=a[i];
        for(int i=1;i<=m;i++) s^=b[i];
        if(s)
        {
            cout<<"No\n";
            continue;
        }
        if(m==1)
        {
            int s=0;
            for(int i=1;i<=n;i++) s^=a[i];
            if(s==b[1])
            {
                cout<<"Yes\n";
                for(int i=1;i<n;i++) cout<<1<<" ";
                cout<<"\n";
            }
            else
            {
                cout<<"No\n";
            }
        }
        else{
            if(c<=2) sub1::solve();
            else if(c<=6) sub2::solve();
        }
    }
    return 0;
}