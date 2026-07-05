#include <cstdio>
#include <algorithm>

constexpr int MAX_N = 200 + 2;
constexpr int MAX_K = 3000 + 2;

int n, k, c, f[MAX_K], g[MAX_K], lst[MAX_K];

char s[MAX_N], t[MAX_N];

bool valid(int n, int m) {
    bool fl = false;
    int ans = 0;

    for (int i = 0; i < m; i++) {
        int p = 1;

        while (p <= n && i + p <= m && s[p] == t[i + p]) {
            ans++;
            p++;
        }

        if (p > n) {
            ans--;
            fl = true;

            continue;
        }

        if (i + p <= m && s[p] > t[i + p]) {
            ans += m - i - p + 1;
        }
    }

    return ans == k && fl;
}

void solve2() {
    int INF = n + 2 * k + 1;

    for (int i = 0; i <= k; i++) {
        f[i] = INF;
    }

    for (int i = 1; i <= k; i++) {
        int c = std::min(i, n - 1);

        g[i] = c * (i + i - c + 1) >> 1;

        if (i >= n && g[i] <= k) {
            f[g[i]] = lst[g[i]] = i;
        }
    }

    for (int i = 1; i <= k; i++) {
        for (int j = 1; j <= k && g[j] < i; j++) {
            if (f[i] > f[i - g[j]] + j + 1) {
                f[i] = f[i - g[j]] + j + 1;
                lst[i] = j;
            }
        }
    }

    if (f[k] == INF) {
        puts("Impossible");
        return;
    }

    while (k) {
        int j = lst[k];

        for (int i = 0; i < j; i++) {
            putchar('0');
        }

        if (k -= g[j]) {
            putchar('1');
        }
    }

    putchar('\n');
}

void solve() {
    scanf("%d%d%s", &n, &k, s + 1);

    bool fl = true;

    for (int i = 1; i <= n; i++) {
        fl &= s[i] == '0';
    }

    if (fl) {
        return solve2();
    }

    bool ok = false;

    for (int len = n; len <= 15 && !ok; len++) {
        for (int S = 0; S < 1 << len && !ok; S++) {
            for (int i = 1; i <= len; i++) {
                t[i] = (S >> (i - 1) & 1) ^ '0';
            }

            t[len + 1] = 0;

            if (valid(n, len)) {
                ok = true;
                break;
            }
        }
    }

    printf("%s\n", ok ? t + 1 : "Impossible");
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    int t;
    scanf("%d%d", &c, &t);

    while (t--) {
        solve();
    }

    return 0;
}
