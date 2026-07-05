#include <bits/stdc++.h>
using namespace std;

const int N = 210, M = 6010;

int c, T;
int n, k;
char s[N], ans[N];

bool dfs(int step, int len)
{
    if (step == len + 1)
    {
        bool flag = false;

        for (int i = 1; i <= len - n + 1; i ++ )
        {
            bool us = true;
            for (int j = 1; j <= n; j ++ )
                if (s[j] != ans[i + j - 1])
                {
                    us = false;
                    break;
                }
            if (us) {flag = true; break; }
        }
        if (!flag) return false;

        string a, b; a.clear();
        int num = 0;
        for (int i = 1; i <= n; i ++ ) a += s[i];
        for (int l = 1; l <= len; l ++ )
        {
            b.clear();
            for (int r = l; r <= len; r ++ )
            {
                b += ans[r];
                if (b > a) break;
                if (b < a) num ++ ;
                if (num > k) return false;
            }
        }
        if (num == k) return true;
        return false;
    }

    ans[step] = '0';
    if (dfs(step + 1, len)) return true;
    ans[step] = '1';
    if (dfs(step + 1, len)) return true;
    return false;
}

void solve_A()
{
    bool flag = false;
    int len = n;
    while (len <= 15 && !(flag = dfs(1, len))) len ++ ;
    if (!flag) puts("Impossible");
    else
    {
        for (int i = 1; i <= len; i ++ )
            printf("%c", ans[i]);
        puts("");
    }
}

void solve_B()
{
    for (int i = 1; i <= n; i ++ ) ans[i] = s[i];
    int cur = n * (n + 1) / 2 - 1;
    if (cur > k || n == 1) puts("Impossible");
    else
    {
        int now = n - 1, cnt = n;
        while (cur < k)
        {
            //cout << cur << ' ' << now << ' ' << k - cur << endl;
            if (cur + now > k) ans[ ++ cnt] = '1', now = 1;
            ans[ ++ cnt] = '0', cur += now, now = min(now + 1, n - 1);
        }
        for (int i = 1; i <= cnt; i ++ ) printf("%c", ans[i]);
        puts("");
    }
}

void solve_C()
{
    puts("Impossible");
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    scanf("%d%d", &c, &T);
    while (T -- )
    {
        scanf("%d%d", &n, &k);
        scanf("%s", (s + 1));
        if (c <= 3) solve_A();
        else if (c <= 6) solve_B();
        else if (c <= 9) solve_C();
        else puts("Impossible");
    }
    return 0;
}
