#include <bits/stdc++.h>
#define fi first
#define se second
#define ll long long
#define ull unsigned ll
#define pii pair<int, int>
using namespace std;
static char buf[1048576], obuf[1048576], Stk[40], *P1 = buf, *P2 = buf, *P3 = obuf, *P4 = Stk;
#define getchar() P1 == P2 && (P2 = (P1 = buf) + fread(buf, 1, 1048576, stdin), P1 == P2) ? EOF : *P1 ++
#define putchar(c) (P3 - obuf < 1048576) ? (*P3 ++ = c) : (fwrite(obuf, 1048576, 1, stdout), P3 = obuf, *P3 ++ = c)
#define flush() fwrite(obuf, P3 - obuf, 1, stdout)
#define file(s) freopen(#s".in", "r", stdin), freopen(#s".out", "w", stdout)
template <typename T> inline void read(T &x)
{
    x = 0; int8_t flag = 1, ch = getchar();
    for (; ch < '0' || ch > '9'; ch = getchar()) ch == '-' && (flag = -1);
    for (; ch >= '0' && ch <= '9'; ch = getchar()) x = (x << 3) + (x << 1) + (ch ^ 48);
    x *= flag;
}
template<typename T, typename... More>
inline void read(T &x, More&... more) {read(x), read(more...);}
inline void print(char c) {putchar(c);}
template <typename T> inline void print(T x)
{
    if (!x) return putchar('0'), void(); if (x < 0) putchar('-'), x = -x;
    while (x) *P4 ++ = x % 10 | 48, x /= 10; while (P4 != Stk) putchar(*-- P4);
}
template<typename T, typename... More>
inline void print(T x, More... more) {print(x), print(more...);}
template <typename T> inline bool ckmax(T &x, T y) {return x < y && (x = y, true);}
template <typename T> inline bool ckmin(T &x, T y) {return y < x && (x = y, true);}
int cas, T, n, k;
namespace Task1
{
    int S;
    inline void solve()
    {
        read(n, k), S = 0; char ch;
        for (int i = 1; i <= n; ++ i)
        {
            ch = getchar();
            while (ch < '0' || ch > '1') ch = getchar();
            S = S << 1 | ch ^ 48;
        }
        bool ok = false;
        for (int len = n, stt, l, r; len <= 15 && !ok; ++ len)
        {
            for (stt = 0; stt < 1 << len; ++ stt)
            {
                bool flg = false;
                for (l = 0; l <= len - n && !flg; ++ l) flg |= (stt >> l & (1 << n) - 1) == S;
                if (!flg) continue;
                int cnt = 0;
                for (l = 0; l < len; ++ l)
                    for (r = l; r < len; ++ r)
                    {
                        int x = (stt >> l) & (1 << r - l + 1) - 1;
                        if (r - l + 1 < n) cnt += x <= (S >> n - (r - l + 1));
                        else if (r - l + 1 == n) cnt += x < S;
                        else cnt += (x >> r - l + 1 - n) < S;
                        // if (len == 2 && stt == 2) cerr << l << ' ' << r << ' ' << x << ' ' << cnt << '\n';
                    }
                if (cnt == k)
                {
                    for (l = len - 1; l != -1; -- l) putchar(stt >> l & 1 | 48);
                    putchar('\n'), ok = true; break;
                }
            }
        }
        if (!ok)
        {
            putchar('I');
            putchar('m');
            putchar('p');
            putchar('o');
            putchar('s');
            putchar('s');
            putchar('i');
            putchar('b');
            putchar('l');
            putchar('e');
            putchar('\n');
        }
    }
    inline void main() {for (read(T); T --; solve());}
}
namespace Task2
{
    int ct[55], f[2005], g[2005];
    inline void Print(int x)
    {
        if (g[x] == 0)
        {
            for (int i = 1; i <= f[x]; ++ i) putchar('0');
            return ;
        }
        // if () cerr << x << ' ' << g[x] << '\n';
        Print(g[x]), putchar('1');
        for (int i = 1; i < f[x] - f[g[x]]; ++ i) putchar('0');
    }
    inline void solve()
    {
        read(n, k); char ch;
        for (int i = 1; i <= n; ++ i)
        {
            ch = getchar();
            while (ch < '0' || ch > '1') ch = getchar();
        }
        if (n * (n + 1) / 2 - 1 > k)
        {
            putchar('I');
            putchar('m');
            putchar('p');
            putchar('o');
            putchar('s');
            putchar('s');
            putchar('i');
            putchar('b');
            putchar('l');
            putchar('e');
            putchar('\n');
            return ;
        }
        memset(f + 1, 0x3f, k << 2);
        for (int i = n, x; (x = i * (i + 1) / 2 - (i - n + 1) * (i - n + 2) / 2) <= k; ++ i)
        {
            f[x] = i, g[x] = 0;
            // cerr << i << ' ' << x << '\n';
        }
        for (int i = n * (n + 1) / 2, j, x; i <= k; ++ i)
        {
            for (j = 1;; ++ j)
            {
                if (j < n) x = j * (j + 1) / 2;
                else x = j * (j + 1) / 2 - (j - n + 1) * (j - n + 2) / 2;
                if (x > i) break;
                if (ckmin(f[i], f[i - x] + j + 1)) g[i] = i - x;
            }
        }
        Print(k), putchar('\n');
    }
    inline void main()
    {
        for (read(T); T --; solve());
    }
}
namespace Task3
{
    int n, k;
    bitset<5050> f[101][2];
    inline int S(int l, int r) {-- l; return r * (r + 1) / 2 - l * (l + 1) / 2;}
    inline void Print(int len, int i, int lst, int j)
    {
        if (!lst)
        {
            if (!j)
            {
                while (i --) putchar('0');
                return ;
            }
            for (int o = 1; o < i; ++ o)
                if (f[i - o][1][j])
                {
                    Print(len, i - o, 1, j);
                    while (o --) putchar('0');
                    return ;
                }
        }
        if (lst)
        {
            int x = (len + 1) * (i - n + 1) - S(n, i);
            if (x == j)
            {
                while (i --) putchar('1');
                return ;
            }
            for (int o = n; o < i; ++ o)
            {
                x = (len + 1) * (o - n + 1) - S(i - o + n, i);
                if (x <= j && f[i - o][0][j - x])
                {
                    Print(len, i - o, 0, j - x);
                    while (o --) putchar('1');
                    return ;
                }
            }
        }
    }
    inline void solve()
    {
        read(n, k); char ch;
        for (int i = 1; i <= n; ++ i)
        {
            ch = getchar();
            while (ch < '0' || ch > '1') ch = getchar();
        }
        if (n * (n + 1) / 2 - 1 > k)
        {
            putchar('I');
            putchar('m');
            putchar('p');
            putchar('o');
            putchar('s');
            putchar('s');
            putchar('i');
            putchar('b');
            putchar('l');
            putchar('e');
            putchar('\n');
            return ;
        }
        // cerr << "-----\n";
        bool ok = false;
        for (int len = 1, i, j, x, lim; len <= 100; ++ len)
        {
            if (len * (len + 1) / 2 <= k) continue;
            lim = len * (len + 1) / 2 - k;
            for (i = 1; i <= len; ++ i) f[i][0].set(0);
            for (i = n; i <= len; ++ i)
                if (x = (len + 1) * (i - n + 1) - S(n, i), x <= lim) f[i][1].set(x);
            for (i = 1; i <= len; ++ i)
            {
                for (j = 1; j <= len - i; ++ j) f[i + j][0] |= f[i][1];
                for (j = n; j <= len - i; ++ j)
                    if (x = (len + 1) * (j - n + 1) - S(i + n, i + j), x <= lim) f[i + j][1] |= f[i][0] << x;
            }
            if (f[len][0][lim])
            {
                Print(len, len, 0, lim);
                ok = true; break;
            }
            if (f[len][1][lim])
            {
                Print(len, len, 1, lim);
                ok = true; break;
            }
            for (i = 1; i <= len; ++ i) f[i][0].reset(), f[i][1].reset();
        }
        if (!ok)
        {
            putchar('I');
            putchar('m');
            putchar('p');
            putchar('o');
            putchar('s');
            putchar('s');
            putchar('i');
            putchar('b');
            putchar('l');
            putchar('e');
        }
        putchar('\n');
    }
    inline void main()
    {
        for (read(T); T --; solve());
    }
}
signed main()
{
    file(string);
    read(cas);
    if (cas <= 3) Task1::main();
    else if (cas <= 6) Task2::main();
    else if (cas <= 9) Task3::main();
    return flush(), 0;
}