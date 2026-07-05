#include<bits/stdc++.h>
using namespace std;
using ld = long double;
using ll = long long;
const ll modp = 998244353;
const int maxn = 250, maxm = 250;
int c, t;
int n, m, a[maxn + 1], b[maxm + 1];
int solve()
{
    int xorsuma = 0, xorsumb = 0;
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> a[i], xorsuma ^= a[i];
    for(int i = 1; i <= m; i++)
        cin >> b[i], xorsumb ^= b[i];
    if(xorsuma != xorsumb)
    {
        cout << "No" << endl;
        return 0;
    }
    cout << "No" << endl;
    return -1;
}
int main()
{
    #ifndef ONLINE_JUDGE
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    #endif
    cin >> c >> t;
    while(t--)
        solve();
    return 0;
}
/*
不可以，大魔法师。
*/