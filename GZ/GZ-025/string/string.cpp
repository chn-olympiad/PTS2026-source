//GZ-025 贵阳市华师一学校 孙宇宸
#include <bits/stdc++.h>
using namespace std;

using ui = unsigned;
using ull = unsigned long long;
using pii = pair<int, int>;

constexpr int N = 5000 + 10;

int c;
int f[N][2];
array<int, 3> g[N][2];

void solve() {
    int n, k;
    string s;
    cin >> n >> k >> s;

    int cnt = count(s.begin(), s.end(), '1');
    if (cnt == 0) {
        if (n == 1) {
            cout << "Impossible\n";
            return ;
        }
        memset(f, 63, sizeof(*f) * (k + 1));
        // memset(g, -1, sizeof(*g) * (k + 1));
        auto pk = [&](int x) {
            int l = max(1, x - n + 2);
            return (l + x) * (x - l + 1) >> 1;
        };
        f[0][0] = 0;
        for (int i = 0; i <= k; ++i) {
            for (int j = 1; ; ++j) {
                if (i + pk(j) > k) {
                    break;
                }
                if (j >= n) {
                    if (f[i + pk(j)][1] > f[i][0] + j + 1) {
                        f[i + pk(j)][1] = f[i][0] + j + 1;
                        g[i + pk(j)][1] = {i, j, 0};
                    }
                    if (f[i + pk(j)][1] > f[i][1] + j + 1) {
                        f[i + pk(j)][1] = f[i][1] + j + 1;
                        g[i + pk(j)][1] = {i, j, 1};
                    }
                } else {
                    if (f[i + pk(j)][0] > f[i][0] + j + 1) {
                        f[i + pk(j)][0] = f[i][0] + j + 1;
                        g[i + pk(j)][0] = {i, j, 0};
                    }
                    if (f[i + pk(j)][1] > f[i][1] + j + 1) {
                        f[i + pk(j)][1] = f[i][1] + j + 1;
                        g[i + pk(j)][1] = {i, j, 1};
                    }
                }
            }
        }

        if (f[k][1] > (1 << 29)) {
            cout << "Impossible\n";
            return ;
        }

        string ans;
        bool flag = false;
        int x = k, y = 1;
        while (x) {
            auto [px, c, py] = g[x][y];

            ans += string(c, '0') + '1';

            x = px;
            y = py;
        }
        ans.pop_back();
        cout << ans << '\n';
        return ;
    }

    // if (c >= 1 && c <= 3) {
        for (int m = n; m <= 15; ++m) {
            for (int S = 0; S < 1 << m; ++S) {
                bool ok = false;
                for (int i = 0; i <= m - n; ++i) {
                    bool flag = true;
                    for (int j = 0; j < n; ++j) {
                        if ((S >> (i + j) & 1) != s[j] - '0') {
                            flag = false;
                            break;
                        }
                    }
                    if (flag) {
                        ok = true;
                        break;
                    }
                }
                if (!ok) {
                    continue;
                }
                int cnt = 0;
                string ss;
                for (int i = 0; i < m; ++i) {
                    ss.clear();
                    for (int j = i; j < m; ++j) {
                        ss.push_back((S >> j & 1) + '0');
                        cnt += ss < s;
                    }
                }
                if (cnt == k) {
                    for (int i = 0; i < m; ++i) {
                        cout.put((S >> i & 1) + '0');
                    }
                    cout.put('\n');
                    return ;
                }
            }
        }
        cout << "Impossible\n";
        return ;
    // }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    int t;
    cin >> c >> t;
    while (t--) {
        solve();
    }
    return 0;
}