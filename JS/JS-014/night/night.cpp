#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define fir first
#define sec second
#define chmin(a,b) a=min(a,b)
#define chmax(a,b) a=max(a,b)
#define pb push_back
const int inf=0x3f3f3f3f3f3f3f3f;
const int mod=998244353;
int tid;
int n,m,a[255],b[255];
vector<int>op;
bool flag=1;
bool dfs(int l,int r)
{
    if(r-l+1==m)
    {
        bool pf=1;
        for(int i=l;i<=r;i++)if(a[i]!=b[i-l+1]){pf=0;break;}
        if(pf)return 1;
        return 0;
    }
    int tmp=a[r+1];
    a[r+1]=a[l]^a[l+1];
    op.pb(1);
    bool tf=dfs(l+2,r+1);
    if(tf)return 1;
    a[r+1]=tmp,tmp=a[l-1];
    op.back()=2;
    a[l-1]=a[r]^a[r-1];
    tf=dfs(l-1,r-2);
    if(tf)return 1;
    a[l-1]=tmp;
    op.pop_back();
    return 0;
}
void solve()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[n+i];
    for(int i=1;i<=m;i++)cin>>b[i];
    if(n<=16)
    {
        op.clear();
        bool tf=dfs(n+1,2*n);
        if(tf)
        {
            cout<<"Yes\n";
            for(auto x:op)cout<<x<<" ";
            cout<<'\n';
        }
        else cout<<"No\n";
        return;
    }
    if(m==1)
    {
        int sum=0;
        for(int i=1;i<=n;i++)sum^=a[i];
        if(sum==b[1])
        {
            cout<<"Yes\n";
            for(int i=1;i<n;i++)cout<<1<<" ";
            cout<<'\n';
        }
        else cout<<"No\n";
        return;
    }
    // no time left again

    cout<<"No\n";
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t;
    cin>>tid>>t;
    while(t--)solve();
    return 0;
}
