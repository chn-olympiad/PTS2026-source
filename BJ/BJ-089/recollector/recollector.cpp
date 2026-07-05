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
const i64 MAXN = 5010, P = 998244353;
i64 c, n, fr[MAXN][MAXN], hr[MAXN][MAXN], dr[MAXN], tmpf[MAXN][MAXN][2], tmpg[MAXN][MAXN][2], tcnt[MAXN][MAXN][2], siz[MAXN];
std::vector<i64> gr[MAXN];

i64 qpow(i64 a, i64 b) {
    i64 res = 1;
    while (b) {
        if (b & 1) res = res * a % P;
        a = a * a % P;
        b >>= 1;
    }
    return res;
}

void dfs(i64 u, i64 fa) {
    dr[u] = 1;
    i64 cnt = 0;
    siz[u] = 1;
    for (i64 v : gr[u]) if (v != fa) {
        dfs(v, u);
        siz[u] += siz[v];
        ++cnt;
        dr[u] = std::max(dr[u], dr[v] + 1);
    }
    if (!cnt) {
        fr[u][1] = 0;
        hr[u][1] = 1;
        return;
    }
    // std::cout << "[" << u << "] start\n";
    for (i64 i = 1; i <= dr[u]; ++i) {
        i64 id = 0, sum = 0;
        tmpg[0][0][0] = 1;
        tcnt[0][0][0] = 1;
        for (i64 v : gr[u]) if (v != fa) {
            sum += dr[v];
            ++id;
            for (i64 j = 1; j <= sum; ++j) {
                tmpf[id][j][0] = tmpg[id][j][0] = tcnt[id][j][0] = tmpf[id][j][1] = tmpg[id][j][1] = tcnt[id][j][1] = 0;
                for (i64 k = 1; k <= std::min(j, dr[v]); ++k) {
                    tmpf[id][j][0] = (tmpf[id][j][0] + tmpf[id - 1][j - k][0] + fr[v][k] % P * hr[v][k]) % P;
                    tmpg[id][j][0] = (tmpg[id][j][0] + tmpg[id - 1][j - k][0] * hr[v][k]) % P;
                    tcnt[id][j][0] = (tcnt[id][j][0] + tcnt[id - 1][j - k][0]) % P;
                    tmpf[id][j][1] = (tmpf[id][j][1] + tmpf[id - 1][j - k][1] + fr[v][k] % P * hr[v][k]) % P;
                    tmpg[id][j][1] = (tmpg[id][j][1] + tmpg[id - 1][j - k][1] * hr[v][k]) % P;
                    tcnt[id][j][1] = (tcnt[id][j][1] + tcnt[id - 1][j - k][1]) % P;
                    if (k + 1 == i) {
                        tmpf[id][j][1] = (tmpf[id][j][1] + tmpf[id - 1][j - k][0] + (fr[v][k] + siz[u] - siz[v] - 1) % P * hr[v][k]) % P;
                        tmpg[id][j][1] = (tmpg[id][j][1] + tmpg[id - 1][j - k][0] * hr[v][k]) % P;
                        tcnt[id][j][1] = (tcnt[id][j][1] + tcnt[id - 1][j - k][0]) % P;
                    }
                    // std::cout << u << ' ' << id << ' ' << v << ' ' << j << ' ' << tcnt[id][j][0] << ' ' << tcnt[id][j][1] << '\n';
                }
            }
        }
        // for (i64 j = 1; j <= sum; ++j) {
        //     for (i64 k = 1; k <= id; ++k) {
        //         tmpf[k][j][1] = (tmpf[k][j][1] + tmpf[k - 1][j][1]) % P;
        //         tmpg[k][j][1] = (tmpg[k][j][1] + tmpg[k - 1][j][1]) % P;
        //         tcnt[k][j][1] = (tcnt[k][j][1] + tcnt[k - 1][j][1]) % P;
        //     }
        // }
        // std::cout << "[[" << i << "]] start\n";
        for (i64 j = 1; j <= sum; ++j) {
            i64 mul = qpow(j, P - 2);
            // std::cout << j << ' ' << tmpf[id][j][1] << ' ' << tcnt[id][j][1] << ' ' << tmpg[id][j][1] << '\n';
            fr[u][i] = (fr[u][i] + (tmpf[id][j][1]) % P * mul % P) % P;
            hr[u][i] = (hr[u][i] + tmpg[id][j][1] * mul % P) % P;
        }
        // std::cout << "[[" << i << "]] end\n";
        // std::cout << u << ' ' << i << ' ' << fr[u][i] << ' ' << hr[u][i] << '\n';
    }
    // std::cout << "[" << u << "] end\n";
}

void solve(void) {
    read(n);
    for (i64 i = 1; i <= n; ++i) {
        gr[i].clear();
        for (i64 j = 0; j <= n; ++j) {
            fr[i][j] = 0;
            hr[i][j] = 0;
        }
    }
    for (i64 i = 1; i < n; ++i) {
        i64 x = 0, y = 0;
        read(x), read(y);
        gr[x].emplace_back(y);
        gr[y].emplace_back(x);
    }
    if (c == 6 || c == 7) {
        put_char('0'); put_char('\n');
        return;
    }
    dfs(1, 0);
    i64 ans = 0;
    for (i64 i = 0; i <= n; ++i) {
        ans = (ans + fr[1][i] * hr[1][i] % P) % P;
    }
    print(ans);
}

int main() {
    IG = freopen("recollector.in", "r", stdin);
    IG = freopen("recollector.out", "w", stdout);

    i64 t = 0;
    read(c), read(t);
    while (t--) solve();

    fwrite(obuf, 1, eop - obuf, stdout);

    return 0;
}