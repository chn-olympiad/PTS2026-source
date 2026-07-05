#include <cstdio>
#include <algorithm>
#include <cstring>
#include <bitset>
constexpr int N = 3005;
char s[N];
std::bitset<N> couldBeDone[N];
struct BF1 {
    char t[N]{};
    int n;
    inline bool cmp(int l, int r) {
        for (int i = l, j = 1; i <= r && j <= n; i++, j++)
            if (t[i] < s[j]) return true;
            else if (t[i] > s[j]) return false;
        return r - l + 1 < n;
    }
    inline void operator()(int n_, int k) {
        n = n_;
        for (int len = 0; len + n <= 15; ++len) {
            for (int llen = 0; llen <= len; ++llen) {
                int rlen = len - llen;
                for (int i = llen + 1; i <= llen + n; i++) t[i] = s[i - llen];
                for (unsigned stl = 0; !(stl >> llen); ++stl)
                    for (unsigned str = 0; !(str >> rlen); ++str) {
                        for (int i = 1, j = 0; j < llen; i++, j++) t[i] = (stl >> j & 1) | '0';
                        for (int i = llen + n + 1, j = 0; j < rlen; i++, j++) t[i] = (str >> j & 1) | '0';
                        int cnt = 0;
                        for (int i = 1; i <= n + len; i++)
                            for (int j = i; j <= n + len; j++)
                                cnt += cmp(i, j);
                        if (cnt == k) {
                            puts(t+1);
                            return;
                        }
                    }
            }
        }
        puts("Impossible");
    }
};
struct BF2 {
    int n;
    int f[N]{}, trans[N]{};
    inline void operator()(int n_, int k) {
        n = n_;
        memset(f, 0x3f, sizeof f);
        f[0] = 0;
        k -= n * (n+1) / 2 - 1;
        if (k < 0) { puts("Impossible"); return; }
        for (int mx = n-1; mx <= k; mx++)
            f[mx] = std::min(f[mx], f[mx - (n-1)] + 1);
        for (int tp = 2; tp--; )
            for (int mx = k; mx >= 1; mx--)
                for (int i = 1, now = 1; i <= n; now += ++i)
                    if (mx >= now) {
                        if (f[mx-now]+i+1 < f[mx])
                            f[mx] = f[mx-now]+i+1, trans[mx] = i;
                    }
        if (f[k]+n > (int)1e9) puts("Impossible");
        else {
            int get = trans[k];
            while (get) {
                for (int i = get; i--; putchar('0'));
                putchar('1');
                get = trans[k -= get*(get+1)/2];
            }
            for (int i = k; i--; putchar('0'));
            printf("%s", s+1);
            putchar('\n');
        }
    }
};
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int TestId, TestCnt, n = 2000, k;
    for (int i = 1; i <= n; i++)
        for (int j = i+1, cur = 0; j <= n; j++) {
            cur += j; if (j > n) break;
            couldBeDone[i].set(j);
        }
    scanf("%d%d", &TestId, &TestCnt);
    while (TestCnt--) {
        scanf("%d%d %s", &n, &k, s+1);
        switch (TestId) {
        case 1: case 2: case 3: { BF1 sol; sol(n, k); break; }
        case 4: case 5: case 6: { BF2 sol; sol(n, k); break; }
        }
    }
    return 0;
}