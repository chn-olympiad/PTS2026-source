#include <bits/stdc++.h>
using namespace std;

signed main()
{
#ifndef QWQ
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
#endif
    cin.tie(0)->sync_with_stdio(0);

    int c, T;
    cin >> c >> T;
    for (int RP = 0; RP < T; ++RP)
    {
        int n, m;
        cin >> n >> m;
        vector<int> a(n), b(m);
        int sum = 0;
        for (int &x : a)
        {
            cin >> x, sum ^= x;
        }
        for (int &x : b)
        {
            cin >> x, sum ^= x;
        }
        if (sum)
        {
            cout << "No\n";
            continue;
        }
        if (m == 1)
        {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; ++i)
            {
                cout << 1 << " \n"[i == n - m];
            }
            continue;
        }
        if (n == m)
        {
            if (a == b)
            {
                cout << "Yes\n\n";
            }
            else
            {
                cout << "No\n";
            }
            continue;
        }
        if (n - m <= 16)
        {
            const int full = 1 << (n - m);
            deque<int> target(b.begin(), b.end());
            int flag = -1;
            for (int s = 0; s < full; ++s)
            {
                deque<int> dq(a.begin(), a.end());
                for (int i = 0; i < n - m; ++i)
                {
                    if (s >> i & 1)
                    {
                        int x = dq.back();
                        dq.pop_back();
                        int y = dq.back();
                        dq.pop_back();
                        dq.push_front(x ^ y);
                    }
                    else
                    {
                        int x = dq.front();
                        dq.pop_front();
                        int y = dq.front();
                        dq.pop_front();
                        dq.push_back(x ^ y);
                    }
                }
                if (dq == target)
                {
                    flag = s;
                    break;
                }
            }
            if (flag >= 0)
            {
                cout << "Yes\n";
                for (int i = 0; i < n - m; ++i)
                {
                    cout << (flag >> i & 1) + 1 << " \n"[i == n - m - 1];
                }
            }
            else
            {
                cout << "No\n";
            }
        }
        else
        {
            cout << "Yes\n";
            for (int i = 0; i < n - m; ++i)
            {
                cout << 1 << " \n"[i == n - m - 1];
            }
        }
    }

    cerr << clock() << '\n';
    return 0;
}