#include "perm.h"
#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using i128 = __int128;
using u128 = unsigned __int128;

using vi = std::vector<int> ;
using vI = std::vector<i64> ;
using str = std::string;
#define pub push_back
#define all(p) p.begin(), p.end()

#define int i64

char x_x;

namespace io {
    #define gc getchar
    #define pc putchar
    inline int rd() {
        int s = 0, f = 1;
        char c = gc();
        while (c < '0' || c > '9') {
            if (c == '-') {
                f = -1;
            }
            c = gc();
        }
        while (c >= '0' && c <= '9') {
            s = (s << 1) + (s << 3) + (c - '0');
            c = gc();
        }
        return s * f;
    }
    static int cc[91];
    inline void pt(int x, char ch = '\n') {
        if (x < 0) {
            pc('-'), x *= -1;
        }
        if (!x) {
            pc('0'), pc(ch);
            return ;
        }
        int tot = 0;
        while (x) {
            cc[++tot] = x % 10 + '0';
            x /= 10;
        }
        for (int i = tot; i; i--) {
            pc(cc[i]);
        }
        pc(ch);
    }
    inline void ptstr(str s) {
        for (auto v : s) {
            pc(v);
        }
    }
}
using io::rd;
using io::pt;
using io::ptstr;

inline int mex(vi id, int l, int r) {
    vi tp;
    for (int i = l; i <= r; i++) {
        tp.pub(id[i]);
    }
    std::sort(all(tp));
    int p = 0;
    for (int i = 0; i < tp.size(); i++) {
        while (i < tp.size() && tp[i] < p) {
            i++;
        }
        if (i == tp.size()) {
            break;
        }
        if (tp[i] == p) {
            p++;
        } else {
            return p;
        }
    }
    return p;
}

inline void chk(int n) {
    std::cerr << n << '\n';
    vi id;
    for (int i = 1; i <= n; i++) {
        id.pub(i - 1);
    }
    vi jw = id;
    std::mt19937 rnd(time(0));
    int ct = 10000;
    do {
        std::shuffle(all(id), rnd);
        vi pre(n + 1), suf(n + 1);
        for (int i = 0; i < n; i++) {
            pre[i] = mex(id, 0, i), suf[i] = mex(id, i, n - 1);
        }
        vi tp = jw;
        do {
            vi pr(n + 1), sf(n + 1);
            for (int i = 0; i < n; i++) {
                pr[i] = mex(tp, 0, i), sf[i] = mex(tp, i, n - 1);
            }
            bool fg = 1;
            for (int i = 0; i < n; i++) {
                fg &= (pr[i] == pre[i]);
                fg &= (sf[i] == suf[i]);
            }
            if (!fg) {
                continue;
            }
            for (int i = 0; i < n; i++) {
                for (int j = i; j < n; j++) {
                    if (mex(id, i, j) != mex(tp, i, j)) {
                        std::cerr << "Wrong check.\n";
                        std::cerr << "len: " << n << '\n';
                        std::cerr << "first Permutation :\n";
                        for (auto v : id) {
                            std::cerr << v << ' ';
                        }
                        std::cerr << '\n';
                        std::cerr << "second Permutation :\n";
                        for (auto v : tp) {
                            std::cerr << v << ' ';
                        }
                        std::cerr << '\n';
                        return ;
                    }
                }
            }
        } while (std::next_permutation(all(tp)));
    } while (std::next_permutation(all(id)));
}

signed main() {
    // freopen("perm.in", "r", stdin);
    // freopen("perm.out", "w", stdout);

    for (int i = 1; i <= 8; i++) {
        chk(i);
    }

    return (0 ^ 0);
}

char y_y;
class __ {
    public: 
    ~__() {
        std::cerr << clock() * 1.0 / CLOCKS_PER_SEC << "Sec\n";
        std::cerr << std::abs(&x_x - &y_y) / 1024. / 1024. << "Mib\n";
    }
}_;