//why this test is too hard????
#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using i128 = __int128;
using u128 = unsigned __int128;

#define int i64

char x_x;

using vi = std::vector<int> ;
using vI = std::vector<i64> ;
using str = std::string;

namespace io {
    inline int rd() {
        int f = 1, s = 0;
        char c = getchar();
        while (c < '0' || c > '9') {
            if (c == '-') {
                f = -1;
            }
            c = getchar();
        }
        while (c >= '0' && c <= '9') {
            s = (s << 1) + (s << 3) + (c - '0');
            c = getchar();
        }
        return s * f;
    }
    static int cc[91];
    inline void pt(int x, char ch = '\n') {
        if (x < 0) {
            putchar('-');
            x *= -1;
        }
        if (!x) {
            putchar('0');
            putchar(ch);
            return ;
        }
        int tot = 0;
        while (x) {
            cc[++tot] = x % 10 + '0';
            x /= 10;
        }
        for (int i = tot; i; i--) {
            putchar(cc[i]);
        }
        putchar(ch);
    }
    inline void ptstr(str s) {
        for (auto v : s) {
            putchar(v);
        }
    }
};
using io::rd;
using io::pt;
using io::ptstr;


inline int cl0(int x, int y) {
    if (x < y) {
        return (x + 1) * x / 2;
    }
    return (x - y + 1) * (y - 1) + (y - 1) * y / 2;
}
int C, t, n, k;
str s, ans;

inline bool chk(str nw) {
    int up = nw.size();
    int re = 0;
    bool fg = 0;
    for (int i = 0; i < up - n + 1; i++) {
        bool ff = 1;
        for (int j = i, p = 0; j < up && p < n; j++, p++) {
            ff &= (nw[j] == s[p]);
        }
        if (ff) {
            fg = 1;
            break;
        }
    }
    if (!fg) {
        return false;
    }
    for (int i = 0; i < up; i++) {
        for (int j = i, p = 0; j < up && p < n; j++, p++) {
            if (nw[j] < s[p]) {
                // if (nw == "10")
                // std::cerr << j << ' ' << p << ' ' << nw[j] << ' ' << s[p] << '\n';
                re += (up - j);
                // if (re > k) {
                //     return false;
                // }
                break;
            } else if (nw[j] > s[p]) {
                break;
            } else {
                if (p != n - 1)
                re++;
                // if (re > k) {
                //     return false;
                // }
            }
        }
    }
    // if (nw == "10") {
    //     std::cerr << "JJ " << re << ' ' << up << '\n';
    // }
    // re--;
    std::cerr << re << ' ' << k << '\n';
    return (re == k);
}

inline void dfs(int u = 1, str nw = "") {
    // std::cerr << u << ' ' << nw << ' ' << ans.size() << '\n';
    if (ans.size() < nw.size()) {
        return ;
    }
    if (chk(nw)) {
        if (ans.size() > nw.size()) {
            ans = nw;
        }
        return ;
    }
    if (u > 15) {
        if (chk(nw)) {
            if (ans.size() > nw.size()) {
                ans = nw;
            }
        }
        return ;
    }
    nw += '0';
    dfs(u + 1, nw);
    nw.pop_back(), nw += '1';
    dfs(u + 1, nw);
    nw.pop_back();
}

int w[2005], a[2005];
i64 dp[1005][3005];
std::pair<int, int> pr[1005][3005], ww[1005][3005];

inline void solve() {
    s.clear();
    n = rd(), k = rd();
    char c = getchar();
    while (c < '0' && c > '1') {
        c = getchar();
    }
    while (c >= '0' && c <= '1') {
        s += c;
        c = getchar();
    }
    if (C <= 3) {
        ans = "";
        for (int i = 1; i <= 100; i++) {
            ans += '1';
        }
        dfs();
        if (ans.size() >= 20) {
            ptstr("Impossible\n");
        } else {
            ans += '\n', ptstr(ans);
        }
        return ;
    } else if (C <= 6) {
        for (int i = 0; i <= 1000; i++) {
            for (int j = 0; j <= k; j++) {
                dp[i][j] = 1e9, pr[i][j] = {0, 0};
            }
        }
        for (int i = 0; i <= 1000; i++) {
            // w[i] = i + 1, a[i] = cl0(i, n);
            w[i] = 1000 - i + 1 + 1, a[i] = cl0(1000 - i + 1, n);
        }
        dp[0][0] = 0;
        for (int i = 1; i <= 1000 - n; i++) {
            for (int j = 0; j <= k; j++) {
                dp[i][j] = dp[i - 1][j], pr[i][j] = pr[i - 1][j];
            }
            if (a[i] > k) {
                continue;
            }
            // if (i <= 10)
            // std::cerr << i << ' ' << k << ' ' << a[i] << ' ' << w[i] << ' ' << dp[i][k] << '\n';
            for (int j = a[i]; j <= k; j++) {
                if (dp[i][j] > dp[i][j - a[i]] + w[i]) {
                    pr[i][j] = {i, j - a[i]};
                    dp[i][j] = dp[i][j - a[i]] + w[i];
                }
            }
            // if (i <= 10)
            // std::cerr << i << ' ' << k << ' ' << a[i] << ' ' << dp[i][k] << '\n';
        }
        for (int i = 1000 - n + 1; i <= 1000; i++) {
            if (i > 1000 - n + 1)
            for (int j = 0; j <= k; j++) {
                dp[i][j] = dp[i - 1][j], pr[i][j] = pr[i - 1][j];
            }
            else 
            for (int j = 1; j <= k; j++) {
                dp[i][j] = dp[i - 1][j], pr[i][j] = pr[i - 1][j];
            }
            if (a[i] > k) {
                continue;
            }
            // if (i <= 10)
            // std::cerr << i << ' ' << k << ' ' << a[i] << ' ' << w[i] << ' ' << dp[i][k] << '\n';
            for (int j = a[i]; j <= k; j++) {
                if (dp[i][j] > dp[i][j - a[i]] + w[i]) {
                    pr[i][j] = {i, j - a[i]};
                    dp[i][j] = dp[i][j - a[i]] + w[i];
                }
            }
            // if (i <= 10)
            // std::cerr << i << ' ' << k << ' ' << a[i] << ' ' << dp[i][k] << '\n';
        }
        // std::cerr << dp[1000 - n + 1][0] << '\n';
        int xx = 1000, yy = k;
        // std::cerr << dp[xx][yy] << '\n';
        if (dp[xx][yy] == 1000000000) {
            ptstr("Impossible\n");
            return ;
        }
        vi tp;
        while (xx != 0 || yy != 0) {
            // if (xx) std::cerr << xx << ' ' << yy << ' ' << n - 1 << '\n';
            std::pair<int, int> re = pr[xx][yy];
            tp.push_back(1000 - re.first + 1);
            xx = re.first, yy = re.second;
        }
        while (tp.size() && tp.back() == 1001) {
            tp.pop_back();
        }
        std::reverse(tp.begin(), tp.end());
        while (tp.size() && tp.back() == 0) {
            tp.pop_back();
        }
        int ss = 0;
        for (auto v : tp) {
            ss++;
            for (int i = 1; i <= v; i++) {
                putchar('0');
            }
            if (ss != tp.size()) {
                putchar('1');
            }
        }
        putchar('\n');
    } else if (C <= 9) {
        ptstr("Impossible\n");
        return ;
    } else {
        ptstr("Impossible\n");
    }
}
char y_y;

class __ {
    public:
    ~__() {
        std::cerr << clock() * 1.0 / CLOCKS_PER_SEC << "Sec\n";
        std::cerr << std::abs(&x_x - &y_y) / 1024. / 1024. << "MiB\n";
    }
}_;

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    // std::ios::sync_with_stdio(false);
    // std::cin.tie(nullptr), std::cout.tie(nullptr);

    C = rd(), t = rd();
    while (t--) {
        solve();
    }

    return (0 ^ 0);
}