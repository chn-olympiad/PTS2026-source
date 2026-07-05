#include <bits/stdc++.h>

using namespace std;

const int N = 255;

int a[N], b[N], c[N];
bool f[N][N];

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int T; scanf("%*d%d", &T);
    while (T--) {
        int n, m, S = 0; scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; ++i) {
            scanf("%d", &a[i]), S ^= a[i];
        }
        for (int i = 1; i <= m; ++i) {
            scanf("%d", &b[i]), b[i] ^= b[i - 1];
        }
        if (S != b[m]) {
            puts("No");
            continue;
        }
        int ok = 0;
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                c[j] = a[(i + j - 1) % n + 1] ^ c[j - 1];
            }
            memset(f, 0, sizeof(f));
            f[0][0] = 1;
            int cur = 0;
            for (int j = 1; j <= m; ++j) {
                ++cur;
                while (cur <= n && c[cur] != b[j]) ++cur;
            }
            if (cur == n) ok = 1;
        }
        if (ok) {
            puts("Yes");
            if (n == m) puts("");
            for (int i = 1; i <= n - m; ++i) printf("%d%c", 1, " \n"[i == n - m]);
        } else {
            puts("No");
        }
    }
    return 0;
}