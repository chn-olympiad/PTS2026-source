#include <bits/stdc++.h>
using namespace std;
const int N = 250, K = 3030, inf = 0x3f3f3f3f;
int ic, T;
int n, k;
char aa[N];
int a[N], b[K], f[K], g[K], ans[K];
void solve() {
    scanf("%d%d%s", &n, &k, aa + 1);
    for (int i = 1; i <= n; ++i) a[i] = aa[i] - '0'; a[n + 1] = -1;
    if (ic <= 3) {
        for (int len = n; len <= 15; ++len) {
            for (int S = 0; S < (1 << len); ++S) {
                for (int j = 1; j <= len; ++j) b[j] = (S >> j - 1) & 1;
                bool nd = 0; int ct = 0;
                for (int i = 1; i + n - 1 <= len; ++i) {
                    bool ok = 1;
                    for (int j = 0; j < n; ++j) ok &= b[j + i] == a[j + 1];
                    nd |= ok;
                }
                if (!nd) continue;
                for (int i = 1; i <= len; ++i) {
                    int fi = i;
                    while (fi <= len && b[fi] == a[fi - i + 1]) {
                        if (fi - i + 1 != n) ++ct;
                        ++fi;
                    }
                    if (fi > len || b[fi] > a[fi - i + 1]) continue;
                    ct += len - fi + 1;
                }
                if (ct == k) {
                    for (int i = 1; i <= len; ++i) printf("%d", b[i]);
                    puts("");
                    return;
                }
            }
        }
        puts("Impossible");
        return;
    }
    if (ic <= 6) {
        for (int i = 1; i <= k; ++i) {
            b[i] = 0;
            for (int j = 1; j < n; ++j) b[i] += max(0, i - j + 1);
        }
        memset(f, 0x3f, sizeof f);
        for (int i = n; i <= k; ++i) if (b[i] <= k) f[b[i]] = i, g[b[i]] = i;
        for (int i = 1; i <= k; ++i) if (b[i] <= k) {
            for (int j = b[i]; j <= k; ++j) {
                if (f[j - b[i]] + i + 1 <= f[j]) f[j] = f[j - b[i]] + i + 1, g[j] = i;
            }
        }
        if (f[k] == inf) return puts("Impossible"), void();
        bool flg = 0;
        int u = k, len = 0;
        while (u) {
            int x = g[u];
            if (flg) ans[++len] = 1; flg = 1;
            for (int i = 1; i <= x; ++i) ans[++len] = 0;
            u -= b[x];
        }
        cerr << len << '\n';
        for (int i = 1; i <= len; ++i) printf("%d", ans[i]); puts("");
        // int chk = 0;
        // for (int i = 1; i <= len; ++i) {
        //     int fi = i;
        //     while (fi <= len && ans[fi] == a[fi - i + 1]) {
        //         if (fi - i + 1 != n) ++chk;
        //         ++fi;
        //     }
        //     if (fi > len || ans[fi] > a[fi - i + 1]) continue;
        //     chk += len - fi + 1;
        // }
        // cerr << "? " << chk << '\n';
        // assert(chk == k);
        return;
    }
    if (ic <= 9) {
        for (int i = 1; i <= k; ++i) ans[i] = 0;
        bool ok = 0;
        for (int len = n; len <= k; ++len) {
            int nd = len * (len + 1) / 2 - k, mx = 0;
            if (nd <= 0) continue;
            for (int i = len; i >= n; --i) mx += len - i + 1;
            if (mx >= nd) {
                for (int i = n; i <= len; ++i) if (nd >= len - i + 1) {
                    for (int j = i - n + 1; j <= i; ++j) ans[j] = 1;
                    nd -= len - i + 1;
                }
                cerr << len << '\n';
                for (int i = 1; i <= len; ++i) printf("%d", ans[i]); puts("");
                // int chk = 0;
                // for (int i = 1; i <= len; ++i) {
                //     int fi = i;
                //     while (fi <= len && ans[fi] == a[fi - i + 1]) {
                //         if (fi - i + 1 != n) ++chk;
                //         ++fi;
                //     }
                //     if (fi > len || ans[fi] > a[fi - i + 1]) continue;
                //     chk += len - fi + 1;
                // }
                // cerr << "? " << chk << '\n';
                // assert(chk == k);
                ok = 1;
                break;
            }
        }
        if (!ok) puts("Impossible");
        return;
    }
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d%d", &ic, &T);
    while (T--) solve();
    return 0;
}