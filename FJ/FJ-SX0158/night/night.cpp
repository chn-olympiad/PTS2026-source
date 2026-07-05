#include <bits/stdc++.h>
#define int long long
#define pii pair <int,int>
#define mpi make_pair
#define fi first
#define se second
using namespace std;
const int maxn=5e3+10;
const int maxm=1e6+10;
const int mod=998244353;
const int INF=1e18;
int c,T,n,m,a[maxn],b[maxn],ans[maxn],flg;
void dfs(int x,vector <int> p)
{
    if (x>n-m)
    {
        int f=1;
        for (int i=1;i<=m;i++) f&=b[i]==p[i-1];
        if (f) flg=1;
        return;
    }
    ans[x]=1;
    vector <int> p1;
    for (int i=2;i<p.size();i++) p1.push_back(p[i]);
    p1.push_back(p[0]^p[1]);
    dfs(x+1,p1);
    if (flg) return;
    reverse(p.begin(),p.end());
    ans[x]=2;
    vector <int> p2;
    for (int i=2;i<p.size();i++) p2.push_back(p[i]);
    p2.push_back(p[0]^p[1]);
    reverse(p2.begin(),p2.end());
    dfs(x+1,p2);
    if (flg) return;
}
void solve()
{
    cin >> n >> m;
    int s=0;
    for (int i=1;i<=n;i++) cin >> a[i],s^=a[i];
    for (int i=1;i<=m;i++) cin >> b[i],s^=b[i];
    if (s)
    {
        cout << "No\n";
        return;
    }
    if (m==1)
    {
        cout << "Yes\n";
        for (int i=1;i<=n-m;i++) cout << "1 ";
        cout << "\n";
        return;
    }
    if (c<=2)
    {
        flg=0;
        vector <int> p;
        for (int i=1;i<=n;i++) p.push_back(a[i]);
        dfs(1,p);
        if (flg)
        {
            cout << "Yes\n";
            for (int i=1;i<=n-m;i++) cout << ans[i] << " ";
            cout << "\n";
        }
        else cout << "No\n";
        return;
    }
    cout << "Yes\n";
    for (int i=1;i<=n-m;i++) cout << "1 ";
    cout << "\n";
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin >> c >> T;
    while (T--) solve();
    return 0;
}
/*

g++ night.cpp -o night -O2 -std=c++14 -Wall

./night



*/