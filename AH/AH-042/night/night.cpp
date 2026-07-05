#include <cstdio>
#include <cstring>
constexpr int N = 505;
int a[N], b[N], c[N];
struct BF1 {
    inline void operator()(int n, int m) {
        int all = n - m;
        for (unsigned st = 0; !(st >> all); ++st) {
            memcpy(c+100, a, sizeof(int) * (n+1));
            int l = 1+100, r = n+100;
            for (int i = 0; i < all; i++)
                if (st >> i & 1) c[++r] = c[l] ^ c[l+1], l += 2;
                else c[--l] = c[r] ^ c[r-1], r -= 2;
            if (memcmp(c+l, b+1, sizeof(int) * m) == 0) {
                puts("Yes");
                for (int i = 0; i < all; i++)
                    printf("%d ", 2 - (st >> i & 1));
                putchar('\n');
                return;
            }
            // printf("St=%d: ", st);
            // for (int i = l; i <= r; i++) printf("%d ", c[i]);
            // putchar('\n');
        }
        puts("No");
    }
};
struct BF2 {
    inline void operator()(int n, int m) {
        int xorsum = 0;
        for (int i = 1; i <= n; i++)
            xorsum ^= a[i];
        if (xorsum == b[1]) {
            puts("Yes");
            for (int i = 1; i < n; i++) printf("1 ");
            putchar('\n');
        }
        else puts("No");
    }
};
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int TestId, TestCnt, n, m;
    scanf("%d%d", &TestId, &TestCnt);
    while (TestCnt--) {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
        for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
        switch (TestId) {
        case 1: case 2: { BF1 sol; sol(n, m); break; }
        case 3: { BF2 sol; sol(n, m); break; }
        }
    }
    return 0;
}