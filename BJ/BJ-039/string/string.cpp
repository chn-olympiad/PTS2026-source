#include <bits/stdc++.h>
#define int long long
using namespace std;
int c, t;
int n, k, qd;
char s[3005], ss[3005];
int cd, ps;
inline char gtc(int i)
{
    if (i <= ps)
    {
        return /*ss[i]*/(cd >> (i - 1)) & 1;
    }
    if (i <= ps + n)
    {
        return s[i - ps] - '0';
    }
    return /*ss[i - n]*/(cd >> (i - n - 1)) & 1;
}
inline bool cmp(int l, int r)
{
    // if (r - l + 1 < n - qd)
    //     return 1;
    // int q = r - l + 1;
    // for (int i = l; i <= r; i++)
    // {
    //     if (gtc(i))
    //     {
    //         q = i - l;
    //         break;
    //     }
    // }
    // if (r - l + 1 - q < n - qd)
    //     return 1;
    // else if (r - l + 1 - q > n - qd)
    //     return 0;
    int le = min(n, r - l + 1);
    for (int i = 1; i <= le; i++)
    {
        char a = gtc(l + i - 1), b = s[i] - '0';
        if (a < b)
            return 1;
        else if (a > b)
            return 0;
    }
    return n > r - l + 1;
}
signed main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%lld %lld", &c, &t);
    // cerr << "aaaa" << endl;
    while (t--)
    {
        scanf("%lld %lld", &n, &k);
        // cerr << n << k << endl;
        scanf("%s", s + 1);
        if (c <= 3)
        {
            int fl = 0;
            for (int i = 0; i <= 15 - n; i++)
            {
                for (int c = 0; c < (1 << i); c++)
                {
                    cd = c;
                    for (int p = 0; p <= i; p++)
                    {
                        ps = p;
                        int cnt = 0;
                        for (int l = 1; l <= i + n; l++)
                        {
                            for (int r = l; r <= i + n; r++)
                            {
                                cnt += cmp(l, r);
                                if (cnt > k)
                                    break;
                            }
                            if (cnt > k)
                                break;
                        }
                        if (cnt == k)
                        {
                            for (int j = 1; j <= n + i; j++)
                                putchar(gtc(j) + '0');
                            putchar('\n');
                            fl = 1;
                            break;
                        }
                    }
                    if (fl)
                        break;
                }
                if (fl)
                    break;
            }
            if (!fl)
                puts("Impossible");
            continue;
        }
    }
    return 0;
}