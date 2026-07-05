#include <bits/stdc++.h>
#define N 255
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
inline void print(const char s[]) {while (*s) putchar(*s ++);}
template <typename T> inline void print(T x)
{
    if (!x) return putchar('0'), void(); if (x < 0) putchar('-'), x = -x;
    while (x) *P4 ++ = x % 10 | 48, x /= 10; while (P4 != Stk) putchar(*-- P4);
}
template<typename T, typename... More>
inline void print(T x, More... more) {print(x), print(more...);}
template <typename T> inline bool ckmax(T &x, T y) {return x < y && (x = y, true);}
template <typename T> inline bool ckmin(T &x, T y) {return y < x && (x = y, true);}
int cas, T, n, m, a[N], b[N];
namespace Task1
{
    deque<int> q;
    inline void solve()
    {
        read(n, m);
        for (int i = 1; i <= n; ++ i) read(a[i]);
        for (int i = 1; i <= m; ++ i) read(b[i]);
        bool ok = false;
        for (int s = 0, i, x, y; s < 1 << n - m; ++ s)
        {
            q.clear();
            for (i = 1; i <= n; ++ i) q.push_back(a[i]);
            for (i = 0; i < n - m; ++ i)
                if (s >> i & 1)
                {
                    x = q.back(), q.pop_back(), y = q.back(), q.pop_back();
                    q.push_front(x ^ y);
                }
                else
                {
                    x = q.front(), q.pop_front(), y = q.front(), q.pop_front();
                    q.push_back(x ^ y);
                }
            bool flg = true;
            for (i = 0; i < m; ++ i)
                if (q[i] != b[i + 1]) {flg = false; break;}
            if (flg)
            {
                print("Yes\n");
                for (i = 0; i < n - m; ++ i) print((s >> i & 1) + 1, ' ');
                putchar('\n'), ok = true; break;
            }
        }
        if (!ok) print("No\n");
    }
    inline void main() {for (read(T); T --; solve());}
}
namespace Task2
{
    inline void solve()
    {
        int s = 0;
        read(n, m);
        for (int i = 1; i <= n; ++ i) read(a[i]), s ^= a[i];
        for (int i = 1; i <= m; ++ i) read(b[i]), s ^= b[i];
        if (!s)
        {
            print("Yes\n");
            for (int i = 1; i < n; ++ i) print(1, ' ');
            print('\n');
        }
        else print("No\n");
    }
    inline void main() {for (read(T); T --; solve());}
}
namespace Task3
{
    inline void solve()
    {
        int s = 0;
        for (int i = 1; i <= n; ++ i) read(a[i]), s ^= a[i];
        for (int i = 1; i <= m; ++ i) read(b[i]), s ^= b[i];
        if (!s)
        {
            print("Yes\n");
            for (int i = 1; i < n; ++ i) print(1, ' ');
            print('\n');
        }
        else print("No\n");
    }
    int sum[N];
    inline int S(int l, int r) {return sum[r] ^ sum[l - 1];}
    inline bool check(int x) {return !(x ^ x & -x);}
    bool f[2][N][N], g[2][N][N];
    inline void solve2()
    {
        for (int i = 1; i <= n; ++ i) read(a[i]), sum[i] = sum[i - 1] ^ a[i];
        for (int i = 1; i <= m; ++ i) read(b[i]);
        if (sum[n] != (b[1] ^ b[2])) return print("No\n");
        for (int l = 0, r, L, R; l < n; ++ l)
            for (r = l + 2; r <= n + 1; ++ r)
            {
                L = l, R = n - r + 1;
                if (S(l + 1, r - 1) == b[1])
                {
                    if (l == 6 && r == 7) cerr << 1 << '\n';
                    if (f[0][L][R] && f[0][0][n - L - R])
                    {
                        print("Yes\n");
                        while (L + R != 1)
                        {
                            if (g[0][L][R]) print(2, ' '), ++ L, R -= 2;
                            else print(1, ' '), ++ R, L -= 2;
                        }
                        L = 0, R = r - l - 1;
                        while (L + R != 1)
                        {
                            if (g[0][L][R]) print(2, ' '), ++ L, R -= 2;
                            else print(1, ' '), ++ R, L -= 2;
                        }
                        return putchar('\n'), void();
                    }
                    if (f[1][L][R] && f[0][n - L - R][0])
                    {
                        print("Yes\n");
                        while (L + R != 1)
                        {
                            if (g[1][L][R]) print(2, ' '), ++ L, R -= 2;
                            else print(1, ' '), ++ R, L -= 2;
                        }
                        L = r - l - 1, R = 0;
                        while (L + R != 1)
                        {
                            if (g[0][L][R]) print(2, ' '), ++ L, R -= 2;
                            else print(1, ' '), ++ R, L -= 2;
                        }
                        return putchar('\n'), void();
                    }
                }
                if (S(l + 1, r - 1) == b[2])
                {
                    if (f[0][L][R] && f[1][0][n - L - R])
                    {
                        print("Yes\n");
                        while (L + R != 1)
                        {
                            if (g[0][L][R]) print(2, ' '), ++ L, R -= 2;
                            else print(1, ' '), ++ R, L -= 2;
                        }
                        L = 0, R = r - l - 1;
                        while (L + R != 1)
                        {
                            if (g[1][L][R]) print(2, ' '), ++ L, R -= 2;
                            else print(1, ' '), ++ R, L -= 2;
                        }
                        return putchar('\n'), void();
                    }
                    if (f[1][L][R] && f[1][n - L - R][0])
                    {
                        print("Yes\n");
                        while (L + R != 1)
                        {
                            if (g[1][L][R]) print(2, ' '), ++ L, R -= 2;
                            else print(1, ' '), ++ R, L -= 2;
                        }
                        L = r - l - 1, R = 0;
                        while (L + R != 1)
                        {
                            if (g[1][L][R]) print(2, ' '), ++ L, R -= 2;
                            else print(1, ' '), ++ R, L -= 2;
                        }
                        return putchar('\n'), void();
                    }
                }
            }
        print("No\n");
    }
    inline void main()
    {
        f[0][1][0] = f[1][0][1] = true;
        for (int u = 1, i, j; u <= 250; ++ u)
            for (j = 0; j <= u; ++ j)
            {
                i = u - j;
                if (!f[0][i][j])
                {
                    if (i >= 2 && f[0][i - 2][j + 1]) g[0][i][j] = 0, f[0][i][j] = true;
                    if (j >= 2 && f[0][i + 1][j - 2]) g[0][i][j] = 1, f[0][i][j] = true;
                }
                if (!f[1][i][j])
                {
                    if (i >= 2 && f[1][i - 2][j + 1]) g[1][i][j] = 0, f[1][i][j] = true;
                    if (j >= 2 && f[1][i + 1][j - 2]) g[1][i][j] = 1, f[1][i][j] = true;
                }
            }
        for (read(T); T --;)
        {
            read(n, m);
            if (m == 1) solve();
            else solve2();
        }
    }
}
signed main()
{
    file(night);
    read(cas);
    if (cas <= 2) Task1::main();
    else if (cas == 3) Task2::main();
    else if (cas <= 6) Task3::main();
    return flush(), 0;
}