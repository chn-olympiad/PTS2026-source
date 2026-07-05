#include <bits/stdc++.h>
using namespace std;
using LL = long long;
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
namespace FastIO {
    char gc() {
        static char buf[1 << 20], *p1, *p2;
        if (p1 == p2) p1 = buf, p2 = buf + fread(buf, 1, 1 << 20, stdin);
        return p1 == p2 ? EOF : *(p1++);
    }
    template <typename T> void read(T &x) {
        char ch; bool op = 0; x = 0;
        do ch = gc(), op |= ch == '-'; while (ch < '0' || ch > '9');
        do x = x * 10 + ch - 48, ch = gc(); while (ch >= '0' && ch <= '9');
        if (op) x = -x;
    }
    template <typename T, typename ...U> void read(T &x, U &...y) { read(x), read(y...); }
    template <typename T> void write(T x, char ed = '\n') {
        static int stk[100]; int tp = 0;
        if (x < 0) putchar('-'), x = -x;
        do stk[++tp] = x % 10, x /= 10; while (x);
        for (; tp; --tp) putchar(stk[tp] + 48);
        putchar(ed);
    }
    template <typename T, typename ...U> void write(T x, U ...y) { write(x, ' '), write(y...); }
}

using namespace FastIO;

// void writeb3(int x, char ed = '\n') {
//     putchar(x >> 2 & 1 | 48);
//     putchar(x >> 1 & 1 | 48);
//     putchar(x & 1 | 48);
//     putchar(ed);
// }

void init() {

}
const int MAXN = 255;
int n, m, a[MAXN], b[MAXN];

bool valid1() {
    int ss = 0;
    for (int i = 1; i <= n; ++i) ss ^= a[i];
    for (int i = 1; i <= m; ++i) ss ^= b[i];
    return !ss;
}

bool valid2() {
    for (int k = 0; k < 30; ++k) {
        int s = 0;
        for (int i = 1; i <= n; ++i) s += a[i] >> k & 1;
        for (int i = 1; i <= m; ++i) s -= b[i] >> k & 1;
        if (s < 0) return false;
    }
    return true;
}
bool check(int S) {
    list<int> t;
    for (int i = 1; i <= n; ++i) t.push_back(a[i]);
    for (int i = 0; i < n - m; ++i) {
        if (S >> i & 1) {
            int u = t.back(); t.pop_back();
            int v = t.back(); t.pop_back();
            // write(u, v, u ^ v);
            t.push_front(u ^ v);
        } else {
            int u = t.front(); t.pop_front();
            int v = t.front(); t.pop_front();
            // write(u, v, u ^ v);
            t.push_back(u ^ v);
        }
    }
    for (int i = 1; i <= m; ++i) {
        if (t.front() != b[i]) return false;
        t.pop_front();
    }
    return true;
}

void mian() {
    read(n, m);
    for (int i = 1; i <= n; ++i) read(a[i]);
    for (int i = 1; i <= m; ++i) read(b[i]);
    // write(n, m);
    if (!valid1() || !valid2()) return puts("No"), void();
    if (n == m) return puts("Yes\n"), void();
    for (int S = 0; S < 1 << (n - m); ++S) {
        if (check(S)) {
            puts("Yes");
            for (int i = 0; i < n - m; ++i) putchar((S >> i & 1) + 49), putchar(' ');
            puts("");
            return;
        }
    } 
    puts("No");
    // for (int i = 1; i <= n; ++i) writeb3(a[i], " \n"[i == n]);
    // for (int i = 1; i <= m; ++i) writeb3(b[i], " \n"[i == m]);
    // puts("Yes");
    // puts("");
}

int main() {
    assert(freopen("night.in", "r", stdin));
    assert(freopen("night.out", "w", stdout));
    int C, T; read(C, T);
    init();
    while (T--) mian();
    return 0;
}