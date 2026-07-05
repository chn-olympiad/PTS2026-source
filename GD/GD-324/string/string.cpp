#include <cstdio>
#include <cstring>
#include <utility>
#define MAXN 19
using namespace std;

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int t, n, k, tmp;
    bool flag, flag2;
    static char str[MAXN], ans[MAXN];
    char ctmp;
    scanf("%d%d", &n, &t);
    while (t--)
    {
        scanf("%d%d%s", &n, &k, str);
        flag = false;
        for (int len = n; len <= 15; ++len)
        {
            if (len * (len + 1) < ((k + 1) << 1))
                continue;
            for (int i = 0; i < (1 << len); ++i)
            {
                for (int j = 0; j < len; ++j)
                    ans[j] = (char)(((i >> j) & 1) + '0');
                ans[len] = '\0';
                flag2 = true;
                for (int j = 0; j <= len - n; ++j)
                {
                    ctmp = exchange(ans[j + n], '\0');
                    if (!strcmp(ans + j, str))
                    {
                        ans[j + n] = ctmp;
                        flag2 = false;
                        break;
                    }
                    ans[j + n] = ctmp;
                }
                if (flag2)
                    continue;
                tmp = 0;
                for (int j = 0; j < len; ++j)
                {
                    for (int p = j; p < len; ++p)
                    {
                        ctmp = exchange(ans[p + 1], '\0');
                        tmp += strcmp(ans + j, str) < 0;
                        ans[p + 1] = ctmp;
                    }
                }
                if (tmp == k)
                {
                    flag = true;
                    break;
                }
            }
            if (flag)
                break;
        }
        if (flag)
            puts(ans);
        else
            puts("Impossible");
    }
    return 0;
}
