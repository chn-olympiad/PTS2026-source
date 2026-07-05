#include <bits/stdc++.h>
#define fi first
#define se second
#define ll long long
#define ull unsigned ll
#define pii pair<int, int>
using namespace std;
static char buf[1048576], obuf[1048576], Stk[40], *P1 = buf, *P2 = buf, *P3 = obuf, *P4 = Stk;
#define getchar() P1 == P2 && (P2 = (P1 = buf) + fread(buf, 1, 1048576, stdin), P1 == P2) ? EOF : *P1 ++
#define putchar(c) (P3 - obuf < 1048576) ? (*P3 ++ = c) : (fwrite(obuf, 1048576, 1, stdout), *P3 ++ = c)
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
int n = 2000000; mt19937 rnd(random_device{}());
signed main()
{
    cout << n << '\n';
    for (int i = 1, x; i <= n; ++ i)
    {
        if (rnd() & 1) cout << -(int)(rnd() % 1000000000 + 1) << ' ';
        else cout << rnd() % 1000000000 + 1 << ' ';
    }
    return flush(), 0;
}