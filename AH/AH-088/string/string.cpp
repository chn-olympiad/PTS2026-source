#include <bits/stdc++.h>
#define ll long long
using namespace std;
namespace usr
{
    ll n, k;
    string s, str, ans;
    bool check(ll x)
    {
        return (k - n + 2 + k) * (n - 1) / 2 == k;
    }
    ll ef()
    {
        ll l = 1, r = 1e8, mid;
        while (l <= r)
        {
            mid = (l + r) >> 1;
            if (check(mid)) r = mid - 1;
            else l = mid + 1;
        }
        return l;
    }
    void dfs()
    {
        if (str.size() > 15 || str.size() > ans.size()) return ;
        if (str.find(s) != -1)
        {
            ll cnt = 0;
            for (int i = 0; i < str.size(); i++)
            {
                for (int j = 1; i + j - 1 < str.size(); j++)
                {
                    if (str.substr(i, j) < s) 
                    {
                        cnt++;
                    }
                }
            }
            if (cnt == k)
            {
                if (ans.size() > str.size()) ans = str;
            }
        }
        str.push_back('0');
        dfs();
        str.pop_back();
        str.push_back('1');
        dfs();
        str.pop_back();
    }
    void solve(ll Case)
    {
        cin >> n >> k >> s;
        {
            ans = "Impossible12341234";
            str = "";
            dfs();
            if (ans.size() <= 15) cout << ans;
            else cout << "Impossible";
        }
        cout << '\n';
    }
    void main()
    {

        ll c, T = 1;
        cin >> c >> T;
        while (T--) solve(c);
    }
};
int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    usr::main();
    return 0;
}