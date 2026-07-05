#include <bits/stdc++.h>
using namespace std;
const int N = 205, M = 3005, INF = 0x3f3f3f3f;
int c, T, n, k;
char s[N];
int a[N], b[N];

void solve1() {
    scanf("\n %d%d", &n, &k);
    scanf("\n %s", s + 1);
    for (int i = 1; i <= n; i++) a[i] = s[i] ^ '0';
    for (int len = n + 1; len <= 15; len++) {
        for (int S = 0; S < (1 << len); S++) {
            for (int j = 1; j <= len; j++) b[j] = (S >> (j - 1)) & 1;
            bool ff = 0;
            for (int j = 1; j + n - 1 <= len; j++) {
                bool flag = 1;
                for (int k = j; k <= j + n - 1; k++) flag &= (b[k] == a[k - j + 1]);
                if (flag) { ff = 1; break; }
            }
            if (!ff) continue;
            // exist
            int cnt = 0;
            for (int i = 1; i <= len; i++) {
                for (int j = i; j <= i + n - 1; j++) {
                    if (b[j] ^ a[j - i + 1]) {  // diff
                        if (b[j] < a[j - i + 1]) cnt += len - j + 1;
                        break;
                    }
                    if (j < i + n - 1) ++cnt;
                }
            }
            if (cnt == k) {
                for (int i = 1; i <= len; i++) putchar(b[i] ^ '0');
                puts("");
                return;
            }
        }
    }
    puts("Impossible");
}

void sub1() {   // n <= 15, A
    while (T--) solve1();
}

int v[M];
int f[M], pre[M];
void solve2() {
    scanf("\n %d%d", &n, &k);
    scanf("\n %s", s + 1);
    for (int i = 1; i <= 3000; i++) {
        v[i] = 0;   // length == i
        for (int j = 1; j <= min(i, n - 1); j++) v[i] += (i - j + 1);
    }
    for (int i = 0; i <= 3000; i++) f[i] = INF, pre[i] = 0;
    for (int i = n; v[i] <= k; i++) f[v[i]] = i, pre[v[i]] = i;
    for (int i = 0; i <= k; i++) {
        for (int j = 1; j <= 3000 && i + v[j] <= k; j++) {
            if (f[i + v[j]] > f[i] + 1 + j) {
                f[i + v[j]] = f[i] + 1 + j;
                pre[i + v[j]] = j;
            }
        }
    }
    // for (int i = 1; i <= 3000 && v[i] <= k; i++) cout << i << ' ' << v[i] << endl;
    if (f[k] == INF) return puts("Impossible"), void();
    int now = k;
    while (now) {
        for (int i = 1; i <= pre[now]; i++) putchar('0');
        // cout << '\t' << pre[now] << ' ' << v[pre[now]] << endl;
        now -= v[pre[now]];
        if (now) putchar('1');
    } putchar('\n');
}

void sub2() {   // s[i] == 0, B
    while (T--) solve2();
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d%d", &c, &T);
    // sub1();
    // sub2();
    if (1 <= c && c <= 3) sub1();
    if (4 <= c && c <= 6) sub2();
    return 0;
}