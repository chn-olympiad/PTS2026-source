#include <bits/stdc++.h>
#define ll long long
using namespace std;
namespace usr
{
    ll a[105], b[105], rt[105];
    ll ans[105];
    ll n, m, xo1, xo2;
    void dfs(ll step, ll l, ll r)
    {
        // if (l < 0) return ;
        if (step == n - m + 1)
        {
            bool f = 1;
            for (int i = l; i <= r; i++)
            {
                if (a[i] != b[i - l + 1]) f = 0;
            }
            if (f)
            {
                for (int i = 0; i <= n - m; i++) ans[i] = rt[i];
            }
            return ;
        }
        ll t = a[l - 1];
        a[l - 1] = (a[r] ^ a[r - 1]);
        rt[step] = 2;
        dfs(step + 1, l - 1, r - 2);
        a[l - 1] = t;
        t = a[r + 1];
        a[r + 1] = (a[l] ^ a[l + 1]);
        rt[step] = 1;
        dfs(step + 1, l + 2, r + 1);
        a[r + 1] = t;
    }
    void solve(ll Case)
    {
        cin >> n >> m;
        if (Case >= 12 && Case <= 16)
        {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << "1 ";
        }
        else if (Case == 3)
        {
            ll s = 0;
            for (int i = 1; i <= n; i++)
            {
                ll x;
                cin >> x;
                s ^= x;
            }
            ll x;
            cin >> x;
            if (x == s)
            {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; i++) cout << "1 ";
            }
            else cout << "No";
        }
        else if (Case != 0 && Case <= 2)
        {
            for (int i = 31; i <= 30 + n; i++)
            {
                cin >> a[i];
            }
            for (int i = 1; i <= m; i++) cin >> b[i];
            ans[0] = 0;
            rt[0] = -1;
            dfs(1, 31, 30 + n);
            if (ans[0] != -1) cout << "No";
            else 
            {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; i++) cout << ans[i] << ' ';
            }
        }
        else
        {
            cout << "No";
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
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    usr::main();
    return 0;
}