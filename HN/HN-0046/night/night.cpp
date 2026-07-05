#include<bits/stdc++.h>
using namespace std;
const int maxn = 255;
int sid, T, n, m;
int a[maxn], b[maxn];
namespace Sub0 {
int c[maxn];
void work() {
    for (int i = 0; i < (1 << n - m); i++) {
        for (int j = 1; j <= n; j++) c[j + 100] = a[j];
        int l = 101, r = 100 + n, fl = 1;
        for (int j = 1; j <= n - m; j++)
            if ((i >> j - 1) & 1) {
                c[l - 1] = c[r] ^ c[r - 1];
                l--, r -= 2;
            }
            else {
                c[r + 1] = c[l] ^ c[l + 1];
                l += 2, r++;
            }
        for (int i = l; i <= r; i++) fl &= (c[i] == b[i - l + 1]);
        if (fl) {
            cout << "Yes" << '\n';
            for (int j = 1; j <= n - m; j++) cout << ((i >> j - 1) & 1) + 1 << ' ';
            cout << '\n';
            return;
        }
    }
    cout << "No" << '\n';
}
}
namespace Sub1 {
int dp[maxn][maxn];
int s[maxn];
map<int, int> mp[3];
void print(int i, int j) {
    if (i > n) {assert(j > m); return;}
    if (j > m) {assert(i > n); return;}
    assert(dp[i][j] > i);
    print(dp[i][j], j + 1);
    for (int k = 1; k < (dp[i][j] - i) / 3; k++) cout << "2 2 1 ";
    cout << "2 2 ";
}
void work() {
    for (int i = 1; i <= n; i++) s[i] = s[i - 1] ^ a[i];
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = 0;
    dp[n + 1][m + 1] = 1;
    for (int j = m; j >= 1; j--) {
        for (int i = 0; i < 3; i++) mp[i].clear();
        for (int i = n; i >= 1; i--) {
            if (mp[i % 3].count(s[i - 1] ^ b[j])) dp[i][j] = mp[i % 3][s[i - 1] ^ b[j]] + 1;
            if (dp[i + 1][j + 1]) mp[i % 3][s[i]] = i;
            // for (int k = i + 3; k <= n; k += 3)
            //     if ((s[k] ^ s[i - 1]) == b[j] && dp[k + 1][j + 1]) {dp[i][j] = k + 1; break;}
        }
    }
    for (int i = 1; i <= m; i++) {
        if (dp[i][i]) {
            cout << "Yes" << '\n';
            print(i, i);
            for (int j = i; j <= m; j++) cout << "1 ";
            cout << '\n';
            return;
        }
        if (a[i] != b[i]) {cout << "No" << '\n'; return;}
    }
    if (n == m) cout << "Yes" << '\n' << '\n';
    else cout << "No" << '\n';
}
}
namespace Sub2 {
int s[maxn], lst[maxn], nxt[maxn];
int f[maxn][maxn], g[maxn][maxn];
int la, ra, lb, rb;
void work() {
    for (int i = 1; i <= n; i++) s[i] = s[i - 1] ^ a[i], lst[i] = (i + n - 2) % n + 1, nxt[i] = i % n + 1;
    la = n, ra = 1; lb = m, rb = 1;
    for (int i = 1; i <= n; i++)
        if (a[i] == 1) la = min(la, i), ra = max(ra, i);
    for (int i = 1; i <= m; i++)
        if (b[i] == 1) lb = min(lb, i), rb = max(rb, i);
    for (int i = 0; i <= n + 1; i++)
        for (int j = 0; j <= m + 1; j++)
            f[i][j] = g[i][j] = 0;
    f[la][lb] = 1; g[ra][rb] = 1;
    for (int j = lb - 1; j >= 1; j--) {
        for (int i = la - 1; i >= 1; i--) {
            if (la - i == lb - j && f[i + 1][j + 1]) f[i][j] = i + 1;
            for (int k = i + 3; k < la; k += 3)
                if ((s[k] ^ s[i - 1]) == b[j] && f[k + 1][j + 1]) f[i][j] = k + 1;
        }
        for (int i = n; i >= ra + 1; i--)
            for (int k = i + 3; k <= n; k += 3)
                if ((s[k] ^ s[i - 1]) == b[j] && f[k % n + 1][j + 1]) f[i][j] = k % n + 1;
        for (int i = n; i >= ra + 1; i--) {
            for (int k = 1; k < la; k++)
                if ((n - i + 1) + k > 1 && (k - (n - i + 1) % 3 + 3) % 3 == 1 && f[k + 1][j + 1] && (s[k] ^ s[n] ^ s[i - 1]) == b[j]) f[i][j] = k + 1;
        }
    }
    for (int j = rb + 1; j <= m; j++) {
        for (int i = ra + 1; i <= n; i++) {
            if (i - ra == j - rb && g[i - 1][j - 1]) g[i][j] = i - 1;
            for (int k = i - 3; k > ra; k -= 3)
                if ((s[i] ^ s[k - 1]) == b[j] && g[k - 1][j - 1]) g[i][j] = k - 1;
        }
        for (int i = 1; i < la; i++)
            for (int k = i - 3; k >= 1; k -= 3)
                if ((s[i] ^ s[k - 1]) == b[j] && g[(k + n - 2) % n + 1][j - 1]) g[i][j] = (k + n - 2) % n + 1;
        for (int i = 1; i < la; i++)
            for (int k = n; k > ra; k--)
                if ((n - k + 1) + i > 1 && ((n - k + 1) - i % 3 + 3) % 3 == 1 && g[k - 1][j - 1] && (s[i] ^ s[n] ^ s[k - 1]) == b[j]) g[i][j] = k - 1;
    }
    // cout << g[n][m] << endl;
    for (int i = 1; i <= n; i++)
        if (f[i][1] && g[lst[i]][m]) {
            cout << "Yes" << '\n';
            for (int j = 1; j <= n - m; j++) cout << 1 << ' ';
            cout << '\n';
            return;
        }
    cout << "No" << '\n';
}
}
void work() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if (m == 1) {
        int res = 0;
        for (int i = 1; i <= n; i++) res ^= a[i];
        if (res != b[1]) {cout << "No" << '\n'; return;}
        cout << "Yes" << '\n';
        for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
        cout << '\n';
        return;
    }
    if (sid <= 2) {Sub0::work(); return;}
    if (sid >= 7 && sid <= 11) {Sub1::work(); return;}
    Sub2::work(); return;
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> sid >> T;
    while (T--) work();
    return 0;
}