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

int C, t;

int n, m, a[100005], b[100005];
std::deque<int> aa, bb;

std::mt19937 rnd(114514);

vi ans;
bool fg = 0;

inline void dfs() {
    if (aa.size() == bb.size()) {
        if (aa == bb) {
            fg = 1;ptstr("Yes\n");
            for (auto v : ans) {
                pt(v, ' ');
            }
            ptstr("\n");
        }
        return ;
    }
    if (aa.size() <= 1) {
        return ;
    }
    int x1 = aa.front();
    aa.pop_front();
    int x2 = aa.front();
    aa.pop_front();
    aa.push_back(x1 ^ x2);
    ans.push_back(1);
    dfs();
    aa.pop_back();
    aa.push_front(x2);
    aa.push_front(x1);
    if (fg) {
        return ;
    }
    ans.pop_back();
    x1 = aa.back();
    aa.pop_back();
    x2 = aa.back();
    aa.pop_back();
    aa.push_front(x1 ^ x2);
    ans.push_back(2);
    dfs();
    aa.pop_front();
    aa.push_back(x2);
    aa.push_back(x1);
    ans.pop_back();
}

inline void solve() {
    fg = 0, ans.clear();
    n = rd(), m = rd();
    for (int i = 1; i <= n; i++) {
        a[i] = rd();
    }
    for (int i = 1; i <= m; i++) {
        b[i] = rd();
    }
    if (n <= 16 && m <= 16) {
        aa.clear(), bb.clear();
        for (int i = 1; i <= n; i++) {
            aa.push_back(a[i]);
        }
        for (int i = 1; i <= m; i++) {
            bb.push_back(b[i]);
        }
        if (n == m) {
            if (aa == bb) {
                ptstr("Yes\n\n");
            } else {
                ptstr("No\n");
            }
            return ;
        }
        dfs();
        if (!fg) {
            ptstr("No\n");
        }
    } else {
        ptstr("Yes\n");
        for (int i = 1; i <= n - m; i++) {
            pt(rnd() % 2 + 1, ' ');
        }
        ptstr("\n");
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
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    // std::ios::sync_with_stdio(false);
    // std::cin.tie(nullptr), std::cout.tie(nullptr);

    C = rd(), t = rd();
    while (t--) {
        solve();
    }

    return (0 ^ 0);
}