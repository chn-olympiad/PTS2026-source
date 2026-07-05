#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 205;
int C, T, n, k, a[N], b[N], sn, c[N], ans, ansi;
char s[N];
void print(int i, int cnt)
{
    if(!cnt) return;
    print(i >> 1, cnt - 1);
    printf("%d", i & 1);
}
int aa(int i, int cnt)
{
    return i << (8 - cnt);
}
int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d %d", &C, &T);
    while(T--)
    {
        scanf("%d %d", &n, &k);
        scanf("%s", s + 1);
        sn = 0;
        for(int x = 1; x <= n; x++) a[x] = s[x] == '1', sn = sn << 1 | a[x];
        if(C <= 3)
        {
            ans = 100;
            for(int l = 0; l <= 15; l++)
            {
                for(int r = 0; r + l + n <= 8; r++)
                {
                    for(int lx = 0; lx < (1 << l); lx++)
                    {
                        for(int rx = 0; rx < (1 << r); rx++)
                        {
                            //if(l + r + n >= ans) continue;
                            int i = lx << n | sn, cnt = l + r + n, kk = 0;
                            i = i << r | rx;
                            // printf("cnt = %d %d %d  ", l, n, r), print(i, cnt), printf("\n");
                            
                            for(int x = 0; x <= cnt; x++) c[cnt - x] = (i >> x) << x;
                            // for(int x = 0; x <= cnt; x++) printf("   %d ", x), print(c[x], cnt);
                            // printf("\n");
                            for(int x = 1; x <= cnt; x++)
                            {
                                for(int y = x; y <= cnt; y++)
                                {
                                    int ss = c[y] - c[x - 1], ns = sn;
                                    // printf("i = "), print(i, cnt), printf("  (%d, %d) ", x, y), print(ss, cnt - x + 1), printf("   "), print(aa(ss, cnt - x + 1), 8), printf("\n");
                                    ss = aa(ss, cnt - x + 1), ns = aa(ns, n);
                                    if(ss < ns || (ss == ns && y - x + 1 < n)) ++kk;
                                    // if(ss < ns) print(ss, 15), printf("(%d)  <  (%d)", ss, ns), print(ns, 15), printf("\n");
                                }
                            }
                            if(kk == k && cnt < ans) ans = cnt, ansi = i;
                        }
                    }
                }
            }
            // printf("ans: %d %d\n", ans, ansi);
            if(ans > 15) printf("Impossible\n");
            else print(ansi, ans), printf("\n");//for(int x = ans - 1; x >= 0; x--) printf((ansi & (1 << x)) ? "1" : "0");
        }
    }
    return 0;
}