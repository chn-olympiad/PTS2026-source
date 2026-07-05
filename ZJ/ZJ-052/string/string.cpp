#include <bits/stdc++.h>
#define em emplace_back
using namespace std;

namespace p0103 {

const int N = 15;
int n, k;
char s[N + 1];

void solve() {
    scanf("%d%d%s", &n, &k, s);
    for (int len = n; len <= N; ++len) {
        for (int S = 0; S < 1 << len; ++S) {
            bool ok = false;
            for (int i = 0; i + n - 1 < len && !ok; ++i) {
                bool had = true;
                for (int j = 0; j < n && had; ++j)
                    had = s[j] - '0' == ((S >> (i + j)) & 1);
                ok |= had;
            }
            if (!ok) continue;

            int res = 0;
            for (int i = 0; i < len; ++i) {
                bool had = true;
                int j;
                for (j = 0; j < n - 1 && i + j < len && had; ++j)
                    if (s[j] - '0' == ((S >> (i + j)) & 1)) ++res;
                    else {
                        had = false;
                        if (s[j] - '0' == 1) res += len - (i + j);
                    }
                if (!had || i + j >= len) continue;
                if (s[n - 1] - '0' > ((S >> (i + j)) & 1)) res += len - (i + j);
            }
            if (res == k) {
                for (int i = len - 1; i >= 0; --i) putchar(((S >> i) & 1) + '0');
                putchar('\n');
                return;
            }
        }
    }
    printf("Impossible\n");
}

} // namespace p0103

namespace p0406 {

const int N = 55, K = 2005;
int n, k, f[K][N];
vector<int> vec[K][N];
char s[N];

int dfs(int a, int m) {
    if (a == 0) return 0;
    if (m <= 0) return 1e9;
    if (f[a][m]) return f[a][m];

    int t = m * (m + 1) / 2;
    f[a][m] = 1e9;
    for (int i = 0; i * t <= a; ++i) {
        int res = dfs(a - i * t, m - 1) + i * (m + 1);
        if (res < f[a][m]) {
            f[a][m] = res;
            vec[a][m] = vec[a - i * t][m - 1];
            for (int j = 0; j < i; ++j)
                vec[a][m].em(m);
        }
    }
    return f[a][m];
}

void solve() {
    scanf("%d%d%s", &n, &k, s);
    k -= n * (n + 1) / 2 - 1;
    if (n == 1 || k < 0) {
        printf("Impossible\n");
        return;
    }

    int nad = 0, an = 1e9;
    for (int ad = 0; ad <= k / (n - 1); ++ad) {
        if (dfs(k - ad * (n - 1), n - 1) < an) {
            an = f[k - ad * (n - 1)][n - 1];
            nad = ad;
        }
    }

    for (const auto& m: vec[k - nad * (n - 1)][n - 1]) {
        for (int i = 0; i < m; ++i) putchar('0');
        putchar('1');
    }
    for (int i = 0; i < nad; ++i) putchar('0');
    for (int i = 0; i < n; ++i) putchar('0');
    putchar('\n');
}

} // namespace p0406

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    int c, t;
    scanf("%d%d", &c, &t);
    while (t--) {
        if (1 <= c && c <= 3) p0103::solve();
        if (4 <= c && c <= 6) p0406::solve();
    }
    return 0;
}

