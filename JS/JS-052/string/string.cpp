#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

#define int long long
#define endl "\n"

using namespace std;

void solve0()
{
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    for (int len = n; len <= 15; ++len)
    {
        int m = 1 << len;
        for (int i = 0; i < m; ++i)
        {
            string t(len, '0');
            for (int j = 0; j < len; ++j)
            {
                t[j] = ((i & (1 << j)) ? '1' : '0');
            }
            int cnt1 = 0, cnt2 = 0;
            for (int j = 0; j < len; ++j)
            {
                for (int k = 1; k <= len - j; ++k)
                {
                    string ts = t.substr(j, k);
                    if (ts < s)
                    {
                        ++cnt1;
                    }
                    else if (k == n && ts == s)
                    {
                        ++cnt2;
                    }
                }
            }
            // cerr << t << " " << cnt1 << " " << cnt2 << "!\n";
            if (cnt1 == k && cnt2 == 1)
            {
                cout << t << endl;
                return;
            }
        }
    }
    cout << "Impossible" << endl;
}

void solve(int c)
{
    solve0();
}

signed main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int c, T;
    cin >> c >> T;
    while (T--)
    {
        solve(c);
    }

    return 0;
}