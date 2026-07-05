#include <cstdio>
#include <iostream>
using namespace std;

char ST;

const int N = 250 + 10;
const char *No = "No", *Yes = "Yes";

int Tid;
int n, m, a[N], b[N];

namespace sub1 {

bool check() {
    if (Tid) return Tid <= 2;
    return n <= 16;
}

int c[N];

void solve() {
    int k = n - m;
    for (unsigned s = 0; s < 1u << k; ++s) {
        for (int i = 1; i <= n; ++i) {
            c[n + i] = a[i];
        }
        int l = n + 1, r = n + n;
        for (int i = 0; i < k; ++i) {
            if (~s & 1u << i) {
                c[++r] = c[l] ^ c[l + 1];
                l += 2;
            } else {
                c[--l] = c[r] ^ c[r - 1];
                r -= 2;
            }
        }
        // if (r - l + 1 != m) throw;
        bool flag = true;
        for (int i = 1; i <= m; ++i) {
            if (c[l + i - 1] != b[i]) {
                flag = false;
                break;
            }
        }
        if (flag) {
            puts(Yes);
            for (int i = 1; i <= k; ++i)
                printf("%d ", 1 + (s >> (i - 1) & 1));
            puts("");
            return;
        }
    }
    puts(No);
}

}

namespace sub2 {

bool check() {
    return m == 1;
}

void solve() {
    int s = 0;
    for (int i = 1; i <= n; ++i) {
        s ^= a[i];
    }
    if (s != b[1]) {
        puts(No);
    } else {
        puts(Yes);
        for (int i = 1; i <= n - m; ++i) {
            printf("1 ");
        }
        puts("");
    }
}

}

namespace sub3 {

bool check() {
    if (Tid) return 4 <= Tid && Tid <= 6;
    return m <= 2;
}

#define ERR() fprintf(stderr, "ERR at #%d\n", __LINE__), exit(1)

int his[N], ht;
bool REV;
inline void O(int x, int y) {
    while (y--) his[++ht] = REV ? 3 - x : x;
}
inline void tol(int x) {
    if (x % 3 != 2) ERR();
    while (x > 2) {
        O(2, 2);
        O(1, 1);
        x -= 3;
    }
    O(2, 1);
}
inline void tor(int x) {
    if (x % 3 != 2) ERR();
    while (x > 2) {
        O(1, 2);
        O(2, 1);
        x -= 3;
    }
    O(1, 1);
}
inline void ydr(int x) {
    // yuan di right
    if (x % 3 != 1) ERR();
    while (x > 1) {
        O(2, 2);
        O(1, 1);
        x -= 3;
    }
}
inline void ydl(int x) {
    if (x % 3 != 1) ERR();
    while (x > 1) {
        O(1, 2);
        O(2, 1);
        x -= 3;
    }
}
inline void zyl(int x) {
    // yi zuo yi you   left=x
    if (x % 3 != 0) ERR();
    while (x > 3) {
        O(1, 2);
        O(2, 1);
        x -= 3;
    }
    O(1, 1);
}

int c[N + 10], ta[N];
int b1, b2;

void succ(int l, int m, int r) {
    printf("%d %d %d\n", l, m, r);
    if (l % 3 != 2) ERR();
    tor(l);
    tor(m);
    ydl(1 + r);
}

bool CHECK() {
    if (n % 3 != 0) {
        ERR();
    }
    int s = 0;
    for (int i = 1; i <= n; ++i) s ^= a[i];
    REV = 0;
    for (int i = 1, x = 0; i < n; ++i) {
        x ^= a[i];
        int y = s ^ x;
        if (i % 3 == 0) continue;
        if (x == b1 && y == b2) {
            if (i % 3 == 1) {
                tol(n - i);
                ydr(i);
                return true;
            }
        }
        if (x == b2 && y == b1) {
            if (i % 3 == 2) {
                tor(i);
                ydl(n - i);
                return true;
            }
        }
    }
    for (int l = 2; l <= n; ++l) {
        int x = 0;
        for (int r = l; r < n; ++r) {
            x ^= a[r];
            int y = s ^ x;
            int w = r - l + 1;
            if (w % 3 == 0) continue;
            bool flag = false;
            int L, R;
            if (x == b1 && y == b2 && w % 3 == 2) flag = true, REV = 0, L = l - 1, R = n - r;
            if (x == b2 && y == b1 && w % 3 == 2) flag = true, REV = 1, L = n - r, R = l - 1;
            if (!flag) continue;
            if (L % 3 == 2) {
                succ(L, w, R);
                return true;
            }
            if (L % 3 == 0 && R % 3 == 1) {
                zyl(L);
                O(2, 1);
                succ(2, w, R - 1);
                return true;
            }
            continue;
            int tmp_ht = ht;
            if (L % 3 == 0 && R % 3 == 2) {
                O(2, 1);
                R -= 2, L += 1;
            }
            if (L % 3 == 0 && R % 3 == 0) {
                O(1, 1);
                L -= 2;
                R += 1;
            }
            if (L % 3 == 1 && R % 3 == 0) {
                if (L >= 3) {
                    O(1, 1);
                    succ(L - 2, w, R + 1);
                    return true;
                }
                if (R >= 0) {
                    O(2, 1);
                    succ(L + 1, w, R - 2);
                    return true;
                }
            }
            if (L % 3 == 1 && R % 3 == 1) {
                if (L >= 3) {
                    O(1, 1);
                    succ(L - 2, w, R + 1);
                    return true;
                }
                if (R >= 3) {
                    O(2, 1);
                    succ(L + 1, w, R - 2);
                    return true;
                }
            }
            ht = tmp_ht;
        }
    }
    return false;
}

#undef ERR

void solve() {
    b1 = b[1], b2 = b[2];
    if (n == m) {
        bool flag = true;
        for (int i = 1; i <= n; ++i)
            flag &= a[i] == b[i];
        if (flag) {
            puts(Yes);
            puts("");
        } else {
            puts(No);
        }
        return;
    }
    if (m == 1) {
        return sub1::solve();
    }
    for (int i = 1; i <= n; ++i) {
        ta[i] = a[i];
    }
    int tn = n;
    int k = tn % 3;
    n = n - k;
    for (unsigned S = 0; S < 1u << k; ++S) {
        for (int i = 1; i <= tn; ++i) {
            c[i + 10] = ta[i];
        }
        int l = 11, r = 10 + tn;
        ht = 0;
        for (int i = 0; i < k; ++i) {
            if (~S & 1u << i) {
                c[++r] = c[l] ^ c[l + 1];
                l += 2;
                his[++ht] = 1;
            } else {
                c[--l] = c[r] ^ c[r - 1];
                r -= 2;
                his[++ht] = 2;
            }
        }
        for (int i = 1; i <= n; ++i) {
            a[i] = c[l + i - 1];
        }
        if (CHECK()) {
            puts(Yes);
            for (int i = 1; i <= ht; ++i)
                printf("%d ", his[i]);
            puts("");
            return;
        }
    }
    puts(No);
}

}

void solve() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= m; ++i) {
        scanf("%d", &b[i]);
    }
#ifndef XuYueming
    if (sub1::check()) return sub1::solve();
    if (sub2::check()) return sub2::solve();
#endif
    // if (sub3::check()) return sub3::solve();
    puts(n % 3 == 0 ? Yes : No);
    if (n % 3 == 0) {
        for (int i = 1; i <= n - m; ++i) {
            printf("1 ");
        }
        puts("");
    }
    // throw;
}

char ED;

int main() {
    fprintf(stderr, "%.2lfMB\n", (double)(&ST - &ED) / 1024. / 1024);
#ifndef XuYueming
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
#endif
    int t;
    scanf("%d%d", &Tid, &t);
    while (t--) {
        solve();
    }
    return 0;
}

// g++ -Wall -Wextra -Wconversion -Wshadow -O2 -std=gnu++14 -static -DXuYueming night.cpp -o night
