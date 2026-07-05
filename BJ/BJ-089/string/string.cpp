#include <bits/stdc++.h>

using i64 = long long;
using PLL = std::pair<i64, i64>;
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

void read(std::string& s) {
    s = "";
    char ch = ' ';
    while (isspace(ch) && ch != EOF) ch = get_char();
    while (!isspace(ch) && ch != EOF) {
        s.push_back(ch);
        ch = get_char();
    }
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
    for (i64 i = 0; i < len; ++i) put_char(s[i]);
}

const i64 MAXN = 210, MAXK = 3010, INF = 0x3f3f3f3f3f3f3f3f;
i64 c, n, k;
std::string s;

namespace sol_bf {
    i64 ans = 16;
    std::string cur_ans;
    std::string t;
    bool check(void) {
        if (t.find(s) == t.npos) return false;
        i64 cnt = 0;
        for (i64 l = 0; l < (i64) t.size(); ++l) {
            i64 f = 0;
            for (i64 r = l; r < (i64) t.size(); ++r) {
                if (!f) {
                    if (r - l >= n) break;
                    if (t[r] != s[r - l]) {
                        if (t[r] < s[r - l]) f = 1;
                        else f = -1;
                    }
                }
                if (f == -1) break;
                if (r - l == n - 1 && !f) break;
                ++cnt;
            }
        }
        return cnt == k;
    }
    void dfs(i64 u) {
        if (u >= ans) return;
        if (check()) {
            cur_ans = t;
            ans = u;
            return;
        }
        t.push_back('0');
        dfs(u + 1);
        t.pop_back();
        t.push_back('1');
        dfs(u + 1);
        t.pop_back();
    }
    void solve(void) {
        // t = "0101";
        // std::cout << check() << '\n';
        // return;
        ans = 16;
        cur_ans = "";
        t = "";
        dfs(0);
        if (ans == 16) {
            print("Impossible\n");
            return;
        }
        print(cur_ans);
        put_char('\n');
    }
}

namespace sol_all_0 {
    i64 vr[MAXK], fr[MAXK][2];
    PLL path[MAXK][2];
    void print_ans(i64 i, i64 j) {
        if (!i) return;
        i64 cnt = path[i][j].first, id = path[i][j].second;
        if (!(i - vr[cnt])) {
            print(std::string(cnt, '0').c_str());
        }
        else {
            print_ans(i - vr[cnt], id);
            put_char('1');
            print(std::string(cnt, '0').c_str());
        }
    }
    void solve(void) {
        for (i64 m = 1; m <= k; ++m) {
            vr[m] = 0;
            for (i64 i = 1; i <= m; ++i) {
                vr[m] += std::min(m - i + 1, n - 1);
            }
        }
        if (k < vr[n]) {
            print("Impossible\n");
            return;
        }
        memset(fr, 0x3f, sizeof(fr));
        fr[0][0] = 0;
        for (i64 i = 1; i <= k; ++i) {
            for (i64 j = 1; vr[j] <= i; ++j) {
                // fr[i] = std::min(fr[i], fr[i - vr[j]] + j);
                if (fr[i][0] > fr[i - vr[j]][0] + j + 1) {
                    fr[i][0] = fr[i - vr[j]][0] + j + 1;
                    path[i][0] = {j, 0};
                }
                if (fr[i][1] > fr[i - vr[j]][1] + j + 1) {
                    fr[i][1] = fr[i - vr[j]][1] + j + 1;
                    path[i][1] = {j, 1};
                }
                if (j >= n) {
                    if (fr[i][1] > fr[i - vr[j]][0] + j + 1) {
                        fr[i][1] = fr[i - vr[j]][0] + j + 1;
                        path[i][1] = {j, 0};
                    }
                }
            }
        }
        if (fr[k][1] >= INF) {
            print("Impossible\n");
        }
        else {
            print_ans(k, 1);
            put_char('\n');
        }
    }
}

void solve(void) {
    read(n), read(k), read(s);
    if (c <= 3) {
        sol_bf::solve();
        return;
    }
    else if (s.find("1") == s.npos) {
        sol_all_0::solve();
        return;
    }
}

int main() {
    IG = freopen("string.in", "r", stdin);
    IG = freopen("string.out", "w", stdout);

    i64 t = 0;
    read(c), read(t);
    while (t--) solve();

    fwrite(obuf, 1, eop - obuf, stdout);

    return 0;
}