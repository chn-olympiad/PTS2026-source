#include <bits/stdc++.h>

using i64 = long long;
using VL = std::vector<i64>;
auto& IG = std::ignore;

#define BUF_SIZ (1 << 23)
char ibuf[BUF_SIZ], *sip = ibuf, *eip = ibuf, obuf[BUF_SIZ], *eop = obuf, *meop = obuf + BUF_SIZ;
#define get_char() (sip == eip && (eip = (sip = ibuf) + fread(ibuf, 1, BUF_SIZ, stdin), sip == eip) ? EOF : *sip++)
#define put_char(ch) (eop == meop && (fwrite(obuf, 1, BUF_SIZ, stdout), eop = obuf), *eop++ = ch)

void read(i64 &x) {
    x = 0;
    i64 f = 1;
    char ch = get_char();
    while (!isdigit(ch) && ch != EOF) {
        if (ch == '-') f = -1;
        ch = get_char();
    }
    while (isdigit(ch)) {
        x = (x << 3) + (x << 1) + (ch ^ 48);
        ch = get_char();
    }
    x *= f;
}

void print_dfs(i64 x) {
    if (x > 9) print_dfs(x / 10);
    put_char((char) (x % 10 + '0'));
}

void print(i64 x, char end_ch = '\n') {
    if (x < 0) {
        put_char('-');
        x = -x;
    }
    print_dfs(x);
    put_char(end_ch);
}

void print(const std::string& s) {
    for (char ch : s) {
        put_char(ch);
    }
}

void print(const char* s) {
    i64 len = strlen(s);
    for (i64 i = 0; i < len; ++i) {
        put_char(s[i]);
    }
}
const i64 MAXN = 1e5 + 10;
i64 c, n, q;
std::vector<i64> gr[MAXN];

namespace sol_1 {
    void solve(void) {
        i64 root = 0;
        for (i64 i = 1; i <= n; ++i) {
            if ((i64) gr[i].size() == n - 1) {
                root = i;
                break;
            }
        }
        auto calc = [&] (const std::vector<i64>& sp, const std::vector<i64>& tp, i64 r) -> i64 {
            i64 res = 0;
            for (i64 s : sp) {
                for (i64 t : tp) {
                    if (s == t) {
                        res += (r >= 1);
                    }
                    else {
                        if (s == root || t == root) {
                            res += (r >= 2);
                        }
                        else {
                            res += (r >= 3);
                        }
                    }
                }
            }
            return res;
        };
        read(q);
        while (q--) {
            i64 s = 0, t = 0, ox = 0, oy = 0, r = 0;
            read(s), read(t), read(ox), read(oy), read(r);
            std::vector<i64> sp, tp;
            if (!ox) {
                sp = {s};
            }
            else {
                if (s == root) {
                    if (t == root) {
                        sp = {s};
                    }
                    else {
                        sp = {s, t};
                    }
                }
                else {
                    if (t == root) {
                        sp = {s, t};
                    }
                    else {
                        sp = {s, root, t};
                    }
                }
            }
            if (!oy) {
                tp = {t};
            }
            else {
                if (s == root) {
                    if (t == root) {
                        tp = {s};
                    }
                    else {
                        tp = {s, t};
                    }
                }
                else {
                    if (t == root) {
                        tp = {s, t};
                    }
                    else {
                        tp = {s, root, t};
                    }
                }
            }
            print(calc(sp, tp, r));
        }
    }
}

namespace sol_2 {
    const i64 MAXM = 25;
    i64 far[MAXN][MAXM], dept[MAXN];
    void dfs(i64 u, i64 fa) {
        far[u][0] = fa;
        dept[u] = dept[fa] + 1;
        for (i64 v : gr[u]) if (v != fa) {
            dfs(v, u);
        }
    }
    i64 lca(i64 x, i64 y) {
        if (dept[x] < dept[y]) std::swap(x, y);
        for (i64 i = 20; i >= 0; --i) {
            if (dept[far[x][i]] >= dept[y]) {
                x = far[x][i];
            }
        }
        if (x == y) return x;
        for (i64 i = 20; i >= 0; --i) {
            if (far[x][i] != far[y][i]) {
                x = far[x][i], y = far[y][i];
            }
        }
        return far[x][0];
    }
    void solve(void) {
        dfs(1, 0);
        for (i64 j = 1; j <= 20; ++j) {
            for (i64 i = 1; i <= n; ++i) {
                far[i][j] = far[far[i][j - 1]][j - 1];
            }
        }
        read(q);
        while (q--) {
            i64 s = 0, t = 0, ox = 0, oy = 0, r = 0;
            read(s), read(t), read(ox), read(oy), read(r);
            if (!ox && !oy) {
                print((i64) (s == t));
            }
            else if ((ox ^ oy) == 1) {
                print(1ll);
            }
            else {
                print(dept[s] + dept[t] - (dept[lca(s, t)] << 1) + 1);
            }
        }
    }
}

namespace sol_bff {
    std::vector<i64> sons[MAXN];
    std::string val[MAXN];
    void dfs(i64 u, i64 fa) {
        sons[u].clear();
        if (fa && gr[u].size() == 1) {
            val[u] = "1";
            sons[u].emplace_back(u);
            return;
        }
        for (i64 v : gr[u]) if (v != fa) {
            dfs(v, u);
            sons[u].insert(sons[u].end(), sons[v].begin(), sons[v].end());
        }
        std::vector<std::string> cur;
        for (i64 v : sons[u]) {
            cur.emplace_back(val[v]);
        }
        std::sort(cur.begin(), cur.end(), std::greater<std::string>());
        val[u] = "";
        for (const std::string& s : cur) {
            val[u] += '<' + s + '>';
        }
        sons[u].emplace_back(u);
    }
    void solve(void) {
        // for (i64 i = 1; i <= n; ++i) {
        //     dfs(i, 0);
        //     for (i64 j = 1; j <= n; ++j) {
        //         std::cout << val[j] << ' ';
        //     }
        //     std::cout << '\n';
        // }
        read(q);
        while (q--) {
            i64 s = 0, t = 0, ox = 0, oy = 0, r = 0;
            read(s), read(t), read(ox), read(oy), read(r);
            dfs(s, 0);
            i64 res = 1;
            for (i64 i = 1; i <= n; ++i) {
                res += (val[i] > val[t]);
            }
            // print(res, ' ');
            if (res <= r) {
                print(1ll);
            }
            else {
                print(0ll);
            }
        }
    }
}

void solve(void) {
    read(c), read(n);
    for (i64 i = 1; i < n; ++i) {
        i64 x = 0, y = 0;
        read(x), read(y);
        gr[x].emplace_back(y);
        gr[y].emplace_back(x);
    }
    if (c == 1) {
        sol_1::solve();
    }
    else if (c == 2) {
        sol_2::solve();
    }
    else {
        sol_bff::solve();
    }
}

int main() {
    IG = freopen("industry.in", "r", stdin);
    IG = freopen("industry.out", "w", stdout);

    solve();

    fwrite(obuf, 1, eop - obuf, stdout);
    
    return 0;
}