#include <cstdio>

constexpr int MAX_N = 250 + 2;

int n, m, a[MAX_N], b[MAX_N], op[MAX_N];

bool solve(int l, int r, int d) {
    if (r - l + 1 == m) {
        bool ok = true;

        for (int i = l; i <= r; i++) {
            if (a[i] != b[i - l + 1]) {
                ok = false;
                break;
            }
        }

        if (!ok) {
            return false;
        }

        puts("Yes");

        for (int i = 0; i < d; i++) {
            printf("%d", op[i]);

            if (i + 1 < d) {
                putchar(' ');
            }
        }

        putchar('\n');

        return true;
    }

    int x = a[l], y = a[l + 1];

    a[r + 1] = x ^ y;
    op[d] = 1;

    if (solve(l + 2, r + 1, d + 1)) {
        return true;
    }

    a[l] = x;
    a[l + 1] = y;

    x = a[r - 1];
    y = a[r];

    a[l - 1] = x ^ y;
    op[d] = 2;

    if (solve(l - 1, r - 2, d + 1)) {
        return true;
    }

    a[r - 1] = x;
    a[r] = y;

    return false;
}

void solve() {
    scanf("%d%d", &n, &m);

    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i + n]);
    }

    for (int i = 1; i <= m; i++) {
        scanf("%d", &b[i]);
    }

    int sum = 0;

    for (int i = 1; i <= n; i++) {
        sum ^= a[i + n];
    }

    for (int i = 1; i <= m; i++) {
        sum ^= b[i];
    }

    if (sum) {
        puts("No");
        return;
    }

    if (m == 1) {
        puts("Yes");

        for (int i = 1; i < n; i++) {
            putchar('1');

            if (i + 1 < n) {
                putchar(' ');
            }
        }

        putchar('\n');
    } else if (!solve(n + 1, n + n, 0)) {
        puts("No");
    }
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    int t;
    scanf("%*d%d", &t);

    while (t--) {
        solve();
    }

    return 0;
}
