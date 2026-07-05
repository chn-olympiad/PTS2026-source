#include <bits/stdc++.h>
using namespace std;
constexpr int N = 210;
bool ST;
int c, n, k;
int a[N], b[N];
int ans[N], len;
string s;
void check(int m) {
    bool ok = 0;
    for (int i = 1; i <= m - n + 1; i++) {
        bool same = 1;
        for (int j = 1; j <= n; j++) if (b[i + j - 1] != a[j]) same = 0;
        if (same) ok = 1;
    }
    if (!ok) return ;
    int num = 0;
    for (int l = 1; l <= m; l++) {
        string t;
        for (int r = l; r <= m; r++) {
            t.push_back(b[r] + '0');
            if (t < s) num++;
        }
    }
    if (num != k) return ;
    if (m >= len) return ;
    len = m;
    for (int i = 1; i <= len; i++) ans[i] = b[i];
}
void dfs(int x) {
    if (x - 1 >= len) return ;
    // 这个 x-1 长度的串是否满足条件？
    check(x - 1);
    if (x > 15) {
        return ;
    }
    b[x] = 0;
    dfs(x + 1);
    b[x] = 1;
    dfs(x + 1);
}
int f[2010], co[2010];
// 表示当前串长为 i，总共 j 个方案，有连续 k 个 1，是否已经包含题目的串
bool dp[80][2010][80][2];
// 注意，最后一个记录了操作是 +0 还是 +1
tuple<int, int, int, int, int> from[80][2010][80][2];
void solve() {
    cin >> n >> k;
    cin >> s;
    bool SubB = 1;
    bool SubC = 1;
    for (int i = 0; i < n; i++) if (s[i] != '0') SubB = 0;
    for (int i = 0; i < n; i++) if (s[i] != '1') SubC = 0;
    for (int i = 0; i < n; i++) a[i + 1] = s[i] - '0';
    if (SubB) {
        if (n == 1) {
            cout << "Impossible\n";
        } else {
            // 本身答案就爆了 k
            if ((2 + n) * (n - 1) / 2 > k) {
                cout << "Impossible\n";
            } else {
                for (int i = 0; i <= k; i++) f[i] = 1e9;
                for (int i = 1; i <= k; i++) {
                    co[i] = 0;
                    for (int l = 1; l < n && l <= i; l++) co[i] += i - l + 1;
                }
                for (int i = n; i <= k && co[i] <= k; i++) f[co[i]] = i;
                for (int i = 0; i <= k; i++) {
                    for (int j = 1; j <= k; j++) {
                        if (i + co[j] > k) break;
                        f[i + co[j]] = min(f[i + co[j]], f[i] + 1 + j);
                    }
                }
                if (f[k] == 1e9) {
                    cout << "Impossible\n";
                } else {
                    string ans;
                    int now = k;
                    while (1) {
                        if (f[now] <= k && n <= f[now] && co[f[now]] == now) {
                            for (int l = 1; l <= f[now]; l++) ans.push_back('0');
                            break;
                        }
                        for (int j = 1; j <= k && co[j] <= now; j++) {
                            if (f[now] == f[now - co[j]] + 1 + j) {
                                for (int l = 1; l <= j; l++) ans.push_back('0');
                                ans.push_back('1');
                                now -= co[j];
                            }
                        }
                    }
                    cout << ans << "\n";
                }
            }
        }
        return ;
    }
    if (SubC) {
        memset(dp, 0, sizeof dp);
        dp[0][0][0][0] = 1;
        for (int i = 1; i <= 70; i++) {
            for (int j = 0; j <= k; j++) {
                for (int l = 0; l <= i; l++) {
                    for (int x = 0; x <= 1; x++) if (dp[i - 1][j][l][x]) {
                        // 在最前面添加 1
                        int v = j;
                        if (l + 1 >= n) {
                            // 连续 1 的个数超过 n，此时只有 n - 1 个贡献
                            v += n - 1;
                        } else {
                            // 全部都能贡献
                            v += i;
                        }
                        if (v <= k) {
                            dp[i][v][l + 1][x | (l + 1 >= n)] |= dp[i - 1][j][l][x];
                            from[i][v][l + 1][x | (l + 1 >= n)] = {i - 1, j, l, x, 1};
                        }

                        // 在最前面加 0
                        v = j + i;
                        if (v <= k) {
                            dp[i][v][0][x] |= dp[i - 1][j][l][x];
                            from[i][v][0][x] = {i - 1, j, l, x, 0};
                        }
                    }
                }
            }
        }
        int mn = 1e9;
        
        for (int i = 1; i <= 70; i++) {
            for (int j = 0; j <= i; j++) {
                if (dp[i][k][j][1]) {
                    mn = i;
                    string ans;
                    int x = i, y = k, z = j, w = 1;
                    while (x >= 1) {
                        auto [xx, yy, zz, ww, op] = from[x][y][z][w];
                        x = xx, y = yy, z = zz, w = ww;
                        ans.push_back(op + '0');
                    }
                    cout << ans << "\n";
                    // len = 1e9;
                    // for (int i = 0; i < ans.size(); i++) b[i + 1] = ans[i] - '0';
                    // check(ans.size());
                    // assert(len == mn);
                    break;
                }
            }
            if (mn != 1e9) break;
        }
        if (mn == 1e9) {
            cout << "Impossible\n";
        }
        return ;
    }
    len = 1e9;
    dfs(1);
    if (len == 1e9) {
        cout << "Impossible\n";
    } else {
        for (int i = 1; i <= len; i++) cout << ans[i];
        cout << "\n";
    }
}
bool ED;
int main() {
    cerr << (&ED - &ST) / 1024.0 / 1024.0 << "\n";
    ios::sync_with_stdio(false), cin.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int T;
    cin >> c >> T;
    while (T--) {
        solve();
    }
}