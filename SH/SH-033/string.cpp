#include <bits/stdc++.h>
using namespace std;
const int N = 205, M = 3005;
int n, K, f[M], g[M], pf[M], pg[M]; string s, t;
void bf() {
    cin >> n >> K >> s;
    for (int k = n; k <= 15; k++) {
        t.resize(k);
        for (int i = 0; i < (1 << k); i++) {
            int cnt = 0, flag = 0;
            for (int j = 0; j < k; j++) t[j] = ((i >> j) & 1) + '0';
            for (int l = 0; l < k; l++) for (int r = l; r < k; r++) {
                string a = t.substr(l, r - l + 1);
                if (a < s) ++cnt;
                if (a == s) flag = 1;
            }
            if (flag && cnt == K) {cout << t << '\n'; return;}
        }
    }
    cout << "Impossible\n";
}
void solve() {
    cin >> n >> K >> s; s = ' ' + s; int a = 0, b = 0;
    for (int i = 1; i <= n; i++) if (s[i] == '0') ++a; else ++b;
    if (b == 0) {
        memset(f, 0x3f, sizeof f), memset(g, 0x3f, sizeof g);
        memset(pf, 0, sizeof pf), memset(pg, 0, sizeof pg);
        f[0] = g[0] = 0;
        for (int i = 1; i <= K; i++) {
            for (int j = 1; j < n; j++) if (j * (j + 1) / 2 <= i) {
                int k = f[i - j * (j + 1) / 2] + (j + 1);
                if (f[i] > k) f[i] = k, pf[i] = j;
            }
            for (int j = n; ; j++) if ((2 * j - n + 2) * (n - 1) / 2 <= i) {
                int k = f[i - (2 * j + 2 - n) * (n - 1) / 2] + (j + 1);
                if (f[i] > k) f[i] = k, pf[i] = j;
            } else break;
        }
        for (int i = 1; i <= K; i++)
            for (int j = n; ; j++) if ((2 * j - n + 2) * (n - 1) / 2 <= i) {
                int k = f[i - (2 * j + 2 - n) * (n - 1) / 2] + (j + 1);
                if (g[i] > k) g[i] = k, pg[i] = j;
            } else break;
        if (K < n * (n + 1) / 2) cout << "Impossible\n";
        else {
            for (int i = 0; i < pg[K]; i++) cout << 0;
            K = K - (2 * pg[K] - n + 2) * (n - 1) / 2;
            while (K) {
                cout << 1;
                for (int i = 0; i < pf[K]; i++) cout << 0;
                K = K - pf[K] * (pf[K] + 1) / 2;
            }
            cout << '\n';
        }
    }
}
int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, T; cin >> c >> T;
    if (c >= 1 && c <= 3) while (T--) bf();
    else while (T--) solve();
}