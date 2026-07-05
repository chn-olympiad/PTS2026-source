#include <bits/stdc++.h>
#define int long long
using namespace std;
int c, t, a[250], b[250];
deque <int> q;
signed main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%lld %lld", &c, &t);
    while (t--)
    {
        int n, m;
        scanf("%lld %lld", &n, &m);
        for (int i = 1; i <= n; i++)
            scanf("%lld", &a[i]);
        for (int i = 1; i <= m; i++)
            scanf("%lld", &b[i]);
        if (c <= 2)
        {
            bool f = 0;
            for (int c = 0; c < (1 << (n - m)); c++)
            {
                for (int i = 1; i <= n; i++)
                    q.push_back(a[i]);
                for (int i = 1; i <= n - m; i++)
                {
                    if ((c >> (i - 1)) & 1)
                    {
                        int x = q.back();
                        q.pop_back();
                        int y = q.back();
                        q.pop_back();
                        q.push_front(x ^ y);
                    }
                    else
                    {
                        int x = q.front();
                        q.pop_front();
                        int y = q.front();
                        q.pop_front();
                        q.push_back(x ^ y);
                    }
                }
                bool bl = 1;
                for (int j = 1; j <= m; j++)
                {
                    int x = q.front();
                    q.pop_front();
                    if (x != b[j])
                    {
                        bl = 0;
                        break;
                    }
                }
                q.clear();
                if (bl)
                {
                    puts("Yes");
                    for (int i = 1; i <= n - m; i++)
                    {
                        putchar(((c >> (i - 1)) & 1) + 1 + '0');
                        putchar(' ');
                    }
                    putchar('\n');
                    f = 1;
                    break;
                }
            }
            if (!f)
                puts("No");
        }
        else if (c <= 3)
        {
            int sum = 0;
            for (int i = 1; i <= n; i++)
                sum ^= a[i];
            if (sum != b[1])
                puts("No");
            else
            {
                puts("Yes");
                for (int i = 1; i <= n - m; i++)
                {
                    putchar('1');
                    putchar(' ');
                }
                putchar('\n');
            }
        }
    }
    return 0;
}