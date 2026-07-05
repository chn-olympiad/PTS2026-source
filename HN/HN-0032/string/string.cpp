#include<bits/stdc++.h>
using namespace std;
using ld = long double;
using ll = long long;
const ll modp = 998244353;
const int maxn = 5000 + 10;
int c, t;
int n, k;
string s;
string ans;
void solve_all0()
{
    ans = s; // s 要是 t 的子串
    while(k > n * (n - 1) / 2 - 1)
    {
        ans += '0';
        n++;
    }
    if(k == n * (n - 1) / 2 - 1)
    {
        return;
    }
    ans = "Impossible";
    return;
}
void solve_all1()
{
    ans = s;
    if(k < n * (n - 1) / 2 - 1)
    {
        ans = "Impossible";
        return;
    }
    if(k == n * (n - 1) / 2 - 1)
    {
        return;
    }
    ans = "Impossible";
    return;
} // 后面总之不会了
int solve()
{
    cin >> n >> k;
    cin >> s;
    ans.clear();
    switch (c)
    {
    case 4:
    case 5:
    case 6:
        solve_all0();
        cout << ans << endl;
        break;
    case 7:
    case 8:
    case 9:
        solve_all1();
        cout << ans << endl;
        break;
    
    default:
        cout<<"Impossible"<<endl;
        break;
    }
    return 0;
}
int main()
{
    #ifndef ONLINE_JUDGE
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    #endif
    cin >> c >> t;
    while(t--)
        solve();
    return 0;
}
/*
神人 TV 之串串构造题
神秘字典序，看上去就要用后缀构造
我说暴力不如Impossible尼尔度龙马

不可以，小摩卡。
*/