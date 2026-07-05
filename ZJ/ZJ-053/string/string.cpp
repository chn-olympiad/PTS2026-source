#include <cstdio>
#include <iostream>
using namespace std;

char ST;

const int N = 2e2 + 10, K = 3e3 + 10;
const char *No = "Impossible";

int Tid;
int n, k;
char s[N];

namespace sub1 {

bool check() {
    if (Tid) return Tid <= 3;
    fprintf(stderr, "running sub1!\n");
    return true;
}

int t[20];

void solve() {
    for (int w = n; w <= 15; ++w) {
        for (unsigned S = 0; S < 1u << w; ++S) {
            for (int i = 1; i <= w; ++i)
                t[i] = (S >> (i - 1)) & 1;
            bool find = false;
            for (int i = 1; i + n - 1 <= w; ++i) {
                bool same = true;
                for (int j = 1; j <= n && same; ++j)
                    same &= t[i + j - 1] == (s[j] ^ 48);
                if (same) {
                    find = true;
                    break;
                }
            }
            if (!find) continue;
            int cnt = 0;
            for (int l = 1; l <= w; ++l) {
                for (int r = l; r <= w; ++r) {
                    int len = r - l + 1;
                    int p = 1;
                    while (p <= len && p <= n && t[l + p - 1] == (s[p] ^ 48))
                        ++p;
                    if (p > len && p > n) {

                    } else if (p > len) {
                        ++cnt;
                    } else if (p > n) {

                    } else {
                        cnt += t[l + p - 1] < (s[p] ^ 48);
                    }
                    if (cnt > k) continue;
                }
                if (cnt > k) continue;
            }
            if (cnt == k) {
                for (int i = 1; i <= w; ++i) putchar('0' | t[i]);
                puts("");
                return;
            }
        }
    }
    puts(No);
}

}

namespace sub2 {

bool check() {
    if (Tid) return 4 <= Tid && Tid <= 6;
    for (int i = 1; i <= n; ++i)
        if (s[i] != '0')
            return false;
    return true;
}

const int N = 55, M = 1e3 + 10, K = 2e3 + 10;
const int inf = 0x3f3f3f3f;

int c[M], f[M][K], g[M][K];

void solve() {
    if (n == 1) {
        puts(No);
        return;
    }
    if (n == 2) {
        if (k == 1) {
            puts(No);
            return;
        }
        for (int i = 1; i <= k; ++i)
            putchar('0');
        puts("");
        return;
    }
    int w = 1;
    while (true) {
        if (w < n - 1) {
            c[w] = w * (w + 1) / 2;
        } else {
            c[w] = (n - 1) * w + (n - 2) * (1 - n) / 2;
        }
        if (c[w] > k) {
            --w;
            break;
        }
        ++w;
    }
    for (int i = 0; i <= w; ++i) {
        for (int j = 0; j <= k; ++j) {
            f[i][j] = inf;
            g[i][j] = -1;
        }
    }
    f[0][0] = 0;
    for (int i = 1; i <= w; ++i) {
        for (int j = 0; j <= k; ++j) {
            if (f[i - 1][j] < f[i][j]) {
                f[i][j] = f[i - 1][j];
                g[i][j] = 1;
            }
            if (j >= c[i] && f[i][j] > f[i][j - c[i]] + i + 1) {
                f[i][j] = f[i][j - c[i]] + i + 1;
                g[i][j] = 2;
            }
        }
    }
    if (f[w][k] == inf) {
        puts(No);
        return;
    }
    int i = w, j = k;
    bool first = true;
    while (i) {
        if (g[i][j] == 1) {
            --i;
        } else {
            if (i < n && first) {
                puts(No);  // here
                return;
            }
            if (!first) {
                putchar('1');
            }
            first = false;
            for (int o = 1; o <= i; ++o) putchar('0');
            j -= c[i];
        }
    }
    puts("");
}

}

void solve() {
    scanf("%d%d%s", &n, &k, s + 1);
#ifndef XuYueming
    if (sub1::check()) return sub1::solve();
    if (sub2::check()) return sub2::solve();
#endif
    throw;
}

char ED;

int main() {
    fprintf(stderr, "%.2lfMB\n", (double)(&ST - &ED) / 1024. / 1024);
#ifndef XuYueming
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
#endif
    int t;
    scanf("%d%d", &Tid, &t);
    while (t--) {
        solve();
    }
    return 0;
}

// g++ -Wall -Wextra -Wconversion -Wshadow -O2 -std=gnu++14 -static -DXuYueming string.cpp -o string
