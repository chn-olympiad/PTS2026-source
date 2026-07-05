#include <bits/stdc++.h>
using namespace std;

int c, T, n, k;
char s[205];
int f[205][3005][2];

struct dat {
    int i, j, p, l;
} g[205][3005][2];

int tag, fl, mn;
char t[20], ans[20];

bool check(int l, int r) {
    for (int i = l; i <= min(r, l + n - 1); i++) {
        if (t[i] < s[i - l + 1]) return true;
        if (t[i] > s[i - l + 1]) return false;
    }
    if (r - l + 1 < n) return true;
    else {
        if (r - l + 1 == n) fl = 1;
        return false;
    }
}

void dfs(int x) {
    if (x > 15) return;
    fl = 0;
    int cnt = 0;
    for (int i = 1; i <= x; i++)
        for (int j = i; j <= x; j++)
            if (check(i, j)) cnt++;
    if (cnt == k) {
        if (fl && x < mn) {
            tag = 1, mn = x;
            for (int i = 1; i <= x; i++)
                ans[i] = t[i];
        }
        return;
    }
    if (cnt > k) return;
    t[x + 1] = '0';
    dfs(x + 1);
    t[x + 1] = '1';
    dfs(x + 1);
}

int judge(int x) {
    x *= 2;
    int t = sqrt(x);
    if (t * (t + 1) == x) return t;
    return -1;
}

void solve() {
    cin >> n >> k;
    cin >> (s + 1);
    if (c <= 3) {
        tag = 0, mn = 1e9;
        dfs(0);
        if (!tag) cout << "Impossible\n";
        else {
            for (int i = 1; i <= mn; i++)
                cout << ans[i];
            cout << '\n';
        }
        return;
    }
    if (c >= 4 && c <= 6) {
        if (n == 1) {
            if (!k) cout << "0\n";
            else cout << "Impossible\n";
            return;
        }
        for (int i = 0; i <= n; i++)
            for (int j = 0; j <= k; j++)
                f[i][j][0] = f[i][j][1] = 1e9;
        f[0][0][0] = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < k; j++) {
                for (int p = 0; p < 2; p++) {
                    for (int l = 1; ; l++) {
                        int cnt = (l < n) ? (l + 1) * l / 2 : (l + l - n + 2) * (n - 1) / 2;
                        if (j + cnt > k) break;
                        if (l < n) {
                            if (f[i][j][0] + l < f[i + 1][j + cnt][0]) {
                                f[i + 1][j + cnt][0] = f[i][j][0] + l;
                                g[i + 1][j + cnt][0] = {i, j, 0, l};
                            }
                            if (f[i][j][1] + l < f[i + 1][j + cnt][1]) {
                                f[i + 1][j + cnt][1] = f[i][j][1] + l;
                                g[i + 1][j + cnt][1] = {i, j, 1, l};
                            }
                        }
                        else {
                            if (f[i][j][0] + l < f[i + 1][j + cnt][1]) {
                                f[i + 1][j + cnt][1] = f[i][j][0] + l;
                                g[i + 1][j + cnt][1] = {i, j, 0, l};
                            }
                            if (f[i][j][1] + l < f[i + 1][j + cnt][1]) {
                                f[i + 1][j + cnt][1] = f[i][j][1] + l;
                                g[i + 1][j + cnt][1] = {i, j, 1, l};
                            }
                        }
                    }
                }
            }
        }
        int mn = f[0][0][1], id = -1;
        for (int i = 0; i <= n; i++)
            if (f[i][k][1] < mn) mn = f[i][k][1], id = i;
        if (id == -1) {
            cout << "Impossible\n";
            return;
        }
        int i = id, j = k, p = 1;
        while (1) {
            for (int ii = 1; ii <= g[i][j][p].l; ii++)
                cout << '0';
            int ti = g[i][j][p].i, tj = g[i][j][p].j, tp = g[i][j][p].p;
            i = ti, j = tj, p = tp;
            if (!i) break;
            cout << '1';
        }
        cout << '\n';
        return;
    }
    /*if (c ==0) {
        for (int i = 0; i <= n; i++)
            for (int j = 0; j <= k; j++)
                f[i][j][0] = f[i][j][1] = 1e9;
        f[0][0][0] = 0;
        //(1 + f[i][j] + i - 1) * (f[i][j] + i - 1) / 2 - j < k
        for (int i = 0; i < n; i++) {
            for (int j = 0; ; j++) {
                if (1LL * (1 + i * n + i - 1) * (i * n + i - 1) / 2 - j > k) break;
                for (int p = 0; p < 2; p++) {
                    for (int l = n; ; l++) {
                        int cnt = (1 + l - n + 1) * (l - n + 1) / 2;
                        if (j + cnt > k) break;
                        if (f[i][j][0] + l < f[i + 1][j + cnt][1]) {
                            f[i + 1][j + cnt][1] = f[i][j][0] + l;
                            g[i + 1][j + cnt][1] = {i, j, 0, l};
                        }
                        if (f[i][j][1] + l < f[i + 1][j + cnt][1]) {
                            f[i + 1][j + cnt][1] = f[i][j][1] + l;
                            g[i + 1][j + cnt][1] = {i, j, 1, l};
                        }
                    }
                }
            }
        }
        int mn = 1e9, ii = -1, jj = -1;
        for (int i = 0; i <= n; i++) {
            for (int j = 0; ; j++) {
                if (1LL * (1 + i * n + i - 1) * (i * n + i - 1) / 2 - j > k) break;
                int all = j + k;
                int len = judge(all);
                if (len != -1 && len >= f[i][j][1] + i - 1) {
                    if (len < mn) mn = len, ii = i, jj = j;
                }
            }
        }
        if (ii == -1) {
            cout << "Impossible\n";
            return;
        }
        int i = ii, j = jj, p = 1;
        int res = mn - f[i][j][1] - i + 1;
        while (1) {
            for (int iii = 1; iii <= g[i][j][p].l; iii++)
                cout << '1';
            int ti = g[i][j][p].i, tj = g[i][j][p].j, tp = g[i][j][p].p;
            i = ti, j = tj, p = tp;
            if (!i) break;
            cout << '0';
        }
        for (int iii = 1; iii <= res; iii++)
            cout << '0';
        return;
    }*/
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin >> c >> T;
    while (T--) solve();
    return 0;
}