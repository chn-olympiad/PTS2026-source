#include <bits/stdc++.h>

/*
bool f[50][50];

bool F(int x, int y) {
    if (x < 0 || y < 0) return false;
    return f[x][y];
}

int main() {
    //f[0][1] = f[1][0] = true;
    f[1][0] = true;
    for (int i = 2; i <= 40; ++i) {
        for (int j = 0; j <= i; ++j) {
            f[j][i - j] = F(j + 1, i - j - 2) | F(j - 2, i - j + 1);
        }
    }
    for (int i = 0; i <= 20; ++i) {
        for (int j = 0; j <= 20; ++j) {
            putchar('0' + (f[i][j] ? 1 : 0));
        }
        putchar('\n');
    }
    return 0;
}
*/

namespace p0102 {

const int N = 100;
int n, m, a[N * 2], b[N], op[N];
bool had;

void dfs(int l, int r) {
    if (r - l + 1 == m) {
        bool ok = true;
        for (int i = l, j = 1; i <= r && ok; ++i, ++j)
            ok = a[i] == b[j];
        if (ok) {
            had = true;
            printf("Yes\n");
            for (int i = 1; i <= n - m; ++i) {
                printf("%d", op[i]);
                if (i != n - m) putchar(' ');
            }
            putchar('\n');
        }
        return;
    }

    op[n - (r - l + 1) + 1] = 1;
    int t1 = a[l], t2 = a[l + 1];
    a[r + 1] = t1 ^ t2;
    dfs(l + 2, r + 1);
    a[l] = t1; a[l + 1] = t2;

    if (had) return;

    op[n - (r - l + 1) + 1] = 2;
    t1 = a[r]; t2 = a[r - 1];
    a[l - 1] = t1 ^ t2;
    dfs(l - 1, r - 2);
    a[r] = t1; a[r - 1] = t2;
}

void solve() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[N + i]);
    for (int i = 1; i <= m; ++i) scanf("%d", &b[i]);

    had = false; dfs(N + 1, N + n);
    if (!had) printf("No\n");
}

} // namespace p0102

namespace p03 {

int n, m;

void solve() {
    scanf("%d%d", &n, &m);
    int a = 0, b, t;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &t);
        a ^= t;
    }
    scanf("%d", &b);
    if (a != b) {
        printf("No\n");
        return;
    }
    printf("Yes\n");
    for (int i = 1; i <= n - m; ++i) {
        putchar('1');
        if (i != n - m) putchar(' ');
    }
    putchar('\n');
}

} // namespace p03

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    int c, t;
    scanf("%d%d", &c, &t);
    while (t--) {
        if (1 <= c && c <= 2) p0102::solve();
        if (c == 3) p03::solve();
    }
    return 0;
}

