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

char y_y;

class __ {
    public:
    ~__() {
        std::cerr << clock() * 1.0 / CLOCKS_PER_SEC << "Sec\n";
        std::cerr << std::abs(&x_x - &y_y) / 1024. / 1024. << "MiB\n";
    }
}_;

signed main() {
    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);

    // std::ios::sync_with_stdio(false);
    // std::cin.tie(nullptr), std::cout.tie(nullptr);

    int a = rd(), b = rd();
    pt(a + b);
    ptstr("Hello");
    pt(114514, ' ');

    return (0 ^ 0);
}