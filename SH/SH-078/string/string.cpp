#include<bits/stdc++.h>
using namespace std;
const int maxn = 202;
char s[maxn];
int main(void)
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, T; scanf("%d%d", &c, &T);
    while (T--)
    {
        int n, k; scanf("%d%d%s", &n, &k, s);
        if (c <= 3)
        {
            int i, j, p, q, l, r, ms = 0;
            for (i=0; i<n; i++) ms = ms * 2 + s[i] - '0';
            for (i=0; i+n<=15; i++)
            for (j=0; j<=i; j++)
            for (p=0; p<(1<<j); p++)
            for (q=0; q<(1<<i-j); q++)
            {
                int cnt = 0, cm = (p<<n+i-j) + (ms<<i-j) + q;
                for (l=0; l<=i; l++)
                {
                    int dm = (cm>>l) & (1<<n)-1;
                    if (dm == ms) cnt += n-1;
                    else if (dm < ms) cnt += n+l;
                    else
                    {
                        for (r=n-1;; r--)
                        if ((dm >> r) > (ms >> r)) break;
                        cnt += n-r-1;
                    }
                }
                for (l=1; l<n; l++)
                for (r=0; r<l; r++)
                {
                    int dm = (cm>>r) & (1<<l)-1; dm <<= n-l+r-1;
                    if (dm <= cm) cnt++;
                }
                if (cnt == k)
                {
                    for (l=n+i-1; l>=0; l--) putchar('0' + ((cm>>l)&1));
                    puts(""); goto THSI;
                }
            }
            puts("Impossible"); continue;
            THSI:;
        }
        else if (c >= 4 && c <= 6)
        {
            vector<char> ans; int i;
            for (i=0; i<n; i++) ans.push_back('0');
            k -= n * (n+1) / 2 - 1; int cur = n;
            if (k < 0)
            {
                puts("Impossible");
                continue;
            }
            while (k)
            {
                if (++cur > k)
                {
                    ans.push_back('1');
                    cur = 0;
                }
                else
                {
                    ans.push_back('0');
                    k -= cur;
                }
            }
            for (i=ans.size()-1; i>=0; i--) putchar(ans[i]);
            puts("");
        }
    }
}
