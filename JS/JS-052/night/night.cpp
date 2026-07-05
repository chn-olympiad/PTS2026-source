#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>

#define int long long
#define endl "\n"

using namespace std;

void solve0()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1);
    vector<int> b(m + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        cin >> b[i];
    }

    int tot = 1 << (n - m);
    vector<int> cur0(n * 3 + 1);
    for (int i = 1; i <= n; ++i)
    {
        cur0[n + i - 1] = a[i];
    }
    for (int i = 0; i < tot; ++i)
    {
        vector<int> cur(cur0);
        int l = n, r = n * 2 - 1;
        for (int j = 0; j < n - m; ++j)
        {
            if (i & (1 << j))
            {
                cur[l - 1] = cur[r] ^ cur[r - 1];
                l -= 1;
                r -= 2;
            }
            else
            {
                cur[r + 1] = cur[l] ^ cur[l + 1];
                l += 2;
                r += 1;
            }
        }
        bool flag = true;
        for (int i = 1; i <= m; ++i)
        {
            if (b[i] != cur[l + i - 1])
            {
                flag = false;
            }
        }
        if (flag)
        {
            cout << "Yes" << endl;
            for (int j = 0; j < n - m; ++j)
            {
                if (i & (1 << j))
                {
                    cout << "2 ";
                }
                else
                {
                    cout << "1 ";
                }
            }
            cout << endl;
            return;
        }
    }
    cout << "No" << endl;
}

void solve1()
{
}

void solve(int c)
{
    if (c == 0)
        solve0();
    else if (c <= 2)
        solve0();
    else
        solve0();
}

signed main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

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