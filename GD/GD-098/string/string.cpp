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
    char readch() {
        char ch;
        do ch = gc(); while (ch <= 32 || ch >= 127);
        return ch;
    }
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

void init() {

}
const int MAXN = 205;
int n, m;
int f[MAXN];

namespace sub1 {
    void print(int T, int k, char ed = '\n') {
        for (int i = 0; i < k; ++i) putchar((T >> i & 1) | 48);
        putchar(ed);
    }
    bool valid(int S, int T, int n, int k) {
        // write(S, T);
        int msk = (1 << n) - 1, f = 0;
        for (int i = 0; i <= k - n; ++i) {
            if ((T >> i & msk) == S) { f = 1; break; }
        }
        if (!f) return false;
        int cnt = 0;
        for (int i = 0; i < k; ++i) 
            for (int j = i + 1; j <= k; ++j) {
                // [i, j)
                int cur = (T & ((1 << j) - 1)) >> i, len = j - i;
                // print(cur, len, ' ');
                if ((S & cur) == S && len >= n) {
                } else if ((S & cur) == cur) {
                    ++cnt;
                } else {
                    int pp = S ^ cur;
                    pp = pp & -pp;
                    if (S & pp) ++cnt;
                }
                // cnt += check(cur);
            }
        // puts("");
        // printf("res:");
        // print(T, k, ' '); write(cnt);
        return cnt == m;
    }
    void solve() {
        int S = 0;
        for (int i = 0; i < n; ++i) S |= f[i + 1] << i;
        for (int k = n; k <= 15; ++k) {
            for (int T = 0; T < 1 << k; ++T) {
                if (valid(S, T, n, k)) {
                    print(T, k);
                    return;
                }
            }
        }
        puts("Impossible");
    }
}

bool allzero() {
    int c = 0;
    for (int i = 1; i <= n; ++i) c |= f[i];
    return !c;
}

namespace sub2 {
    void solve() {
        int cur = n * (n + 1) / 2 - 1, len = n;
        write(cur, m);
        while (cur < m) cur += n, ++len;
        if (cur > m) puts("Impossible");
        else {
            for (int i = 1; i <= len; ++i) putchar(48);
            puts("");
        }
    }
}

int fval() {
    int res = n - 1;
    for (int i = 2, j; i <= n; ++i) {
        for (j = i; j <= n; ++j) {
            if (f[j] != f[j - i + 1]) {
                res += f[j] ? j - i : n - i + 1;
                break;
            }
        }
        if (j == n + 1) res += n - i + 1;
    }
    return res;
}

// namespace sub3 {
//     int nxt[MAXN], h[MAXN];
//     bitset<3005> F[MAXN][MAXN];
//     void solve() {
//         nxt[1] = 0; h[0] = h[1] = 0;
//         for (int i = 2; i <= n; ++i) {
//             int p = nxt[i - 1];
//             while (p && f[i] != f[p + 1]) p = nxt[p];
//             nxt[i] = p + (f[p + 1] == f[i]);
//             h[i] = nxt[i] ? h[nxt[i]] + 1 : 0;
//         }
//         F[n][].set(fval());
//         for (int len = n + 1; ; ++len) {
//             for ();
//         }
//     }
// }

void mian() {
    read(n, m);
    for (int i = 1; i <= n; ++i) f[i] = readch() & 1;
    if (fval() > m) puts("Impossible");
    else if (n <= 15) sub1::solve();
    // else sub3::solve();
}

int main() {
    assert(freopen("string.in", "r", stdin));
    assert(freopen("string.out", "w", stdout));
    int C, T; read(C, T);
    init();
    while (T--) mian();
    return 0;
}