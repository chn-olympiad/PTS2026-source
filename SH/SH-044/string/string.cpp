#include <bits/stdc++.h>
using namespace std;
std::string s;
int c, T, n, k;
namespace BF {
    inline bool check(const std::string &t) {
        int n = t.size(), cnt = 0;
        for (int i = 0; i < n; i++) {
            std::string cur;
            for (int j = i; j < n; j++) {
                cur += t[j];
                if (cur < s) cnt++;
                if (cnt > k) return false;
            }
        }
        return cnt == k;
    }
    inline void solve(void) {
        for (int l = 1; l + s.size() <= 15; l++) {
            for (int S = 0; S < (1 << l); S++) {
                std::string cur;
                for (int i = 0; i < l; i++) {
                    cur += char('0' + (S >> i & 1));
                }
                for (int i = 0; i <= l; i++) {
                    std::string tmp = cur;
                    tmp.insert(i, s);
                    if (check(tmp)) {
                        cout << tmp << '\n';
                        return;
                    }
                }
            }
        }
        cout << "Impossible\n";
    }
}
namespace Zero {
    int val[3010], dp[3010], fr[3010];
    inline void solve(void) {
        if (n == 1) {
            cout << "Impossible\n";
            return;
        }
        for (int i = 1; i <= k; i++) {
            dp[i] = 1e9, fr[i] = -1;
        }
        for (int i = 1;; i++) {
            val[i] = 0;
            for (int j = 1; j < n; j++) {
                val[i] += max(0, i - j + 1);
            }
            if (val[i] > k && i > n) break;
            for (int j = val[i]; j <= k; j++) {
                if (dp[j] > dp[j - val[i]] + i + 1) {
                    dp[j] = dp[j - val[i]] + i + 1;
                    fr[j] = i;
                }
            }
        }
        std::string res;
        for (int i = n; val[i] <= k; i++) {
            if (dp[k - val[i]] == 1e9) continue;
            int tmp = k - val[i];
            std::string cur(i, '0');
            while (tmp > 0) {
                cur += "1";
                cur += string(fr[tmp], '0');
                tmp -= val[fr[tmp]];
            }
            if (res.empty() || cur.size() < res.size()) {
                res = cur;
            }
        }
        if (res.empty()) {
            cout << "Impossible\n";
        } else {
            cout << res << '\n';
        }
    }
}
namespace One {
    const int N = 510, K = 3010;
    bool dp[N][K], fv[N][K];
    int fi[N][K], fj[N][K];
    inline void print(int i) {
        int j = k;
        std::string ans;
        while (i > 0) {
            int ni = fi[i][j], nj = fj[i][j];
            if (fv[i][j] == 0) {
                ans += '0';
            } else {
                ans += string(i - ni, '1');
            }
            i = ni, j = nj;
        }
        if (ans.find(s) == string::npos) {
            cout << "Impossible\n";
        } else {
            cout << ans << '\n';
        }
    }
    inline void solve(void) {
        memset(dp, 0, sizeof(dp));
        memset(fv, 0, sizeof(fv));
        memset(fi, -1, sizeof(fi));
        memset(fj, -1, sizeof(fj));
        dp[0][0] = true;
        for (int i = 0; i + 1 < N; i++) {
            if (dp[i][k]) return print(i);
            for (int j = 0; j <= k; j++) {
                if (!dp[i][j]) continue;
                if (j + i + 1 <= k) {
                    dp[i + 1][j + i + 1] = 1;
                    fi[i + 1][j + i + 1] = i;
                    fj[i + 1][j + i + 1] = j;
                    fv[i + 1][j + i + 1] = 0;
                }
                int cur = 0;
                for (int c = 1; c + i < N; c++) {
                    if (c < n) {
                        cur += c + i;
                    } else {
                        cur += n - 1;
                    }
                    if (cur + j > k) break;
                    dp[i + c][j + cur] = 1;
                    fi[i + c][j + cur] = i;
                    fj[i + c][j + cur] = j;
                    fv[i + c][j + cur] = 1;
                }
            }
        }
        cout << "Impossible\n";
    }
}
inline void solve(void) {
    cin >> n >> k >> s;
    int z = count(s.begin(), s.end(), '0');
    if (z == n) {
        Zero::solve();
    } else if (z == 0) {
        One::solve();
    } else {
        BF::solve();
    }
}
inline void optimizeIO(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL), cout.tie(NULL);
}
int main(int argc, char const *argv[]) {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    optimizeIO(), cin >> c >> T;
    while (T--) solve();
    return 0;
}
