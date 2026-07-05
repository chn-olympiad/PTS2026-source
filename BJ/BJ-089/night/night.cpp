#include <bits/stdc++.h>

using i64 = long long;
auto& IG = std::ignore;
#define BUF_SIZ (1 << 23)
char ibuf[BUF_SIZ], *sip = ibuf, *eip = ibuf, obuf[BUF_SIZ], *eop = obuf, *meop = obuf + BUF_SIZ;
#define get_char() (sip == eip && (eip = (sip = ibuf) + fread(ibuf, 1, BUF_SIZ, stdin), sip == eip) ? EOF : *sip++)
#define put_char(ch) (eop == meop && (fwrite(obuf, 1, BUF_SIZ, stdout), eop = obuf), *eop++ = ch)

void read(i64& x) {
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

void print(std::string s) {
    for (char ch : s) {
        put_char(ch);
    }
}

void print(const char* s) {
    print(std::string(s));
}

const i64 MAXN = 310;
i64 c, n, m, ar[MAXN], br[MAXN];

namespace sol_bf {
    std::vector<i64> path;
    std::list<i64> lst;
    bool check(void) {
        i64 *p = br + 1;
        for (auto it = lst.begin(); it != lst.end(); ++it, ++p) {
            if (*it != *p) {
                return false;
            }
        }
        return true;
    }
    void print_path(void) {
        print("Yes\n");
        for (i64 x : path) print(x, ' ');
        put_char('\n');
    }
    bool dfs(void) {
        // std::cerr << lst.size() << ' ' << n << ' ' << m << '\n';
        if ((i64) lst.size() == m) {
            if (check()) {
                print_path();
                return true;
            }
            return false;
        }
        i64 x = lst.front();
        lst.pop_front();
        i64 y = lst.front();
        lst.pop_front();
        lst.emplace_back(x ^ y);
        path.emplace_back(1);
        if (dfs()) return true;
        lst.pop_back();
        lst.emplace_front(y);
        lst.emplace_front(x);
        x = lst.back();
        lst.pop_back();
        y = lst.back();
        lst.pop_back();
        lst.emplace_front(x ^ y);
        path.pop_back();
        path.emplace_back(2);
        if (dfs()) return true;
        lst.pop_front();
        lst.emplace_back(y);
        lst.emplace_back(x);
        path.pop_back();
        return false;
    }
    void solve(void) {
        lst.clear();
        for (i64 i = 1; i <= n; ++i) {
            lst.emplace_back(ar[i]);
        }
        path.clear();
        if (!dfs()) print("No\n");
    }
}

namespace sol_m1 {
    void solve(void) {
        i64 sum1 = 0, sum2 = 0;
        for (i64 i = 1; i <= n; ++i) sum1 ^= ar[i];
        for (i64 i = 1; i <= m; ++i) sum2 ^= br[i];
        if (sum1 == sum2) {
            print("Yes\n");
            for (i64 i = 1; i <= n - m; ++i) {
                print("1 ");
            }
            put_char('\n');
        }
        else {
            print("No\n");
        }
    }
}

void solve(void) {
    read(n), read(m);
    for (i64 i = 1; i <= n; ++i) {
        read(ar[i]);
    }
    for (i64 i = 1; i <= m; ++i) {
        read(br[i]);
    }
    if (n <= 16) {
        sol_bf::solve();
        return;
    }
    else if (m == 1) {
        sol_m1::solve();
        return;
    }
}

int main() {
    IG = freopen("night.in", "r", stdin);
    IG = freopen("night.out", "w", stdout);

    i64 t = 0;
    read(c), read(t);
    while (t--) solve();

    fwrite(obuf, 1, eop - obuf, stdout);

    return 0;
}