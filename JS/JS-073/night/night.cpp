#include <bits/stdc++.h>
#define cyn cin
using namespace std;

void sl3()
{
    int n, m, a, r = 0;
    cyn >> n >> m;
    for (int i = 1; i <= n; i++)
        cyn >> a,
        r ^= a;
    cyn >> a;
    if (r == a)
    {
        cout << "Yes\n";
        for (int i = 1; i < n; i++)
            cout << "1 ";
        cout << "\n";
    }
    else
        cout << "No\n";
}

void sl2()
{
    int n, m;
    cyn >> n >> m;
    int a[n + 1], b[m + 1];
    for (int i = 1; i <= n; i++)
        cyn >> a[i];
    for (int j = 1; j <= m; j++)
        cyn >> b[j];
    int op[n - m + 1], r1, r2;
    bool bl;
    deque <int> q;
    for (int i = 0; i < (1 << n - m); i++)
    {
        while (! q.empty())
            q.pop_back();
        for (int j = 0; j < n - m; j++)
            if ((i >> j) & 1)
                op[j + 1] = 1;
            else
                op[j + 1] = 2;
        for (int j = 1; j <= n; j++)
            q.push_back(a[j]);
        for (int j = 1; j <= n - m; j++)
            if (op[j] == 1)
                r1 = q.front(),
                q.pop_front(),
                r2 = q.front(),
                q.pop_front(),
                q.push_back(r1 ^ r2);
            else
                r1 = q.back(),
                q.pop_back(),
                r2 = q.back(),
                q.pop_back(),
                q.push_front(r1 ^ r2);
        bl = 1;
        for (int j = 1; j <= m; j++)
            if (b[j] != q.front())
            {
                bl = 0;
                break;
            }
            else
                q.pop_front();
        if (bl)
        {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++)
                cout << op[i] << " ";
            cout << "\n";
            return;
        }
    }
    cout << "No\n";
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cyn.tie(0);
    cout.tie(0);
    int c, t;
    cyn >> c >> t;
    if (c == 3)
    {
        while (t--)
            sl3();
        return 0;
    }
    if (c <= 2)
    {
        while (t--)
            sl2();
        return 0;
    }
    return 0;
}
