#include <bits/stdc++.h>
#ifdef LOCAL
#define debug(...) fprintf(stderr, __VA_ARGS__)
#else
#define debug(...) ((void)0)
#endif

#define FOR(i, a, b) for (ui i = a; i <= (b); ++i)
#define REP(i, a, b) for (ui i = a; i < (b); ++i)
#define RFOR(i, a, b) for (ui i = (a) + 1; i-- > (b); )
#define RREP(i, a, b) for (ui i = a; i > (b); --i)

using namespace std;
using ui = unsigned int;
using i64 = long long;
using u64 = unsigned long long;

// istream &fin = cin;
ifstream fin("string.in");
// ostream &fout = cout;
ofstream fout("string.out");

ui tid;
ui N, K;
string s;

ui bit_width(ui n) {
    return 32 - __builtin_clz(n);
}
namespace solution1 {
    void solve() {
        REP(i, 2, 1u << 16) {
            ui len = bit_width(i) - 1;
            if (len < s.size()) {
                continue;
            }
            string t;
            for (ui j = 0; j < len; ++j) {
                t += (i >> j & 1) + '0';
            }
            FOR(j, 0, len - s.size()) {
                if (t.substr(j, s.size()) == s) {
                    goto found;
                }
            }
            continue;
found:
            ui sum = 0;
            for (ui j = 0; j < len; ++j) {
                ui lcp = 0;
                while (lcp < s.size() && lcp < len - j && s[lcp] == t[j + lcp]) {
                    ++lcp;
                }
                if (lcp == s.size()) {
                    sum += lcp - 1;
                } else if (lcp == len - j) {
                    sum += lcp;
                } else {
                    sum += (s[lcp] < t[j + lcp] ? lcp : len - j);
                }
            }
            if (sum == K) {
                fout << t << "\n";
                return;
            }
        }
        // assert(false);
        fout << "Impossible\n";
    }
} // ns sol1

namespace solution2 {
    constexpr ui MAXK = 2005;
    ui cnt[MAXK];
    ui dp[MAXK][MAXK], dp1[MAXK][MAXK], pre[MAXK][MAXK], pre1[MAXK][MAXK];

    void solve() {
        if (N == 1) {
            fout << "Impossible\n";
            return;
        }
        fill_n(dp[0] + 1, K, ui(1e9));
        fill_n(dp1[0], K + 1, ui(1e9));
        ui i = 1;
        while (true) {
            cnt[i] = cnt[i - 1] + min(i, N - 1);
            if (cnt[i] > K) {
                --i;
                break;
            }
            // debug("cnt[%u]=%u\n", i, cnt[i]);
            copy_n(dp[i - 1] + 1, K, dp[i] + 1);
            copy_n(dp1[i - 1], K + 1, dp1[i]);
            FOR(j, cnt[i], K) {
                if (dp1[i][j - cnt[i]] + i + 1 < dp1[i][j]) {
                    dp1[i][j] = dp1[i][j - cnt[i]] + i + 1;
                    pre1[i][j] = 1;
                } else {
                    pre1[i][j] = 0;
                }
                if (dp[i][j - cnt[i]] + i + 1 < dp[i][j]) {
                    dp[i][j] = dp[i][j - cnt[i]] + i + 1;
                    pre[i][j] = 1;
                } else {
                    pre[i][j] = 0;
                }
                if (i >= N) {
                    // debug("bad\n");
                    if (dp[i][j - cnt[i]] + i + 1 < dp1[i][j]) {
                        dp1[i][j] = dp[i][j - cnt[i]] + i + 1;
                        pre1[i][j] = 2;
                    }
                }
            }
            ++i;
        }
        // debug("%u!!!\n", dp1[i][K]);
        if (dp1[i][K] == ui(1e9)) {
            fout << "Impossible\n";
            return;
        }
        string ans;
        ui j = K;
        ui (*cdp)[MAXK] = dp1;
        while (i) {
            if (pre[i][j]) {
                // debug("make %u\n", i);
                ans.insert(ans.end(), i, '0');
                ans += '1';
                if (pre[i][j] == 2) {
                    cdp = dp;
                }
                j -= cnt[i];
            } else {
                --i;
            }
        }
        // debug("len=%zu\n", ans.size());
        ans.pop_back();
        fout << ans << "\n";
    }
} // ns sol2
namespace solution3 {
    constexpr ui MAXN = 55, MAXK = 2005;
    ui f[MAXN][MAXK][2];
    tuple<ui, ui, bool, bool> pre[MAXN][MAXK][2];
    struct Node {
        ui lcp, sum;
        bool ap;
    };
    queue<Node> miyu;

    void output(ui lcp, ui sum, bool ap) {
        while (sum) {
            bool bit;
            tie(lcp, sum, ap, bit) = pre[lcp][sum][ap];
            fout << bit;
        }
        fout << "\n";
    }
    void solve() {
        memset(f, 0x3f, sizeof(f));
        f[0][0][0] = 0;
        while (!miyu.empty()) {
            miyu.pop();
        }
        miyu.push(Node{0, 0, false});
        while (!miyu.empty()) {
            auto [lcp, sum, ap] = miyu.front();
            miyu.pop();
            // debug("%u %u %u %u\n", lcp, sum, ui(ap), f[lcp][sum][ap]);
            if (sum == K && ap) {
                output(lcp, sum, ap);
                return;
            }
            ui nlcp, nsum;
            bool nap;
            // 1
            nlcp = min(lcp + 1, N);
            nsum = sum + min(lcp + 1, N - 1);
            if (nsum <= K) {
                nap = ap || (nlcp == N);
                if (f[nlcp][nsum][nap] == 0x3f3f3f3f) {
                    f[nlcp][nsum][nap] = f[lcp][sum][ap] + 1;
                    pre[nlcp][nsum][nap] = make_tuple(lcp, sum, ap, true);
                    miyu.push(Node{nlcp, nsum, nap});
                }
            }
            // 0
            nlcp = 0;
            nsum = sum + f[lcp][sum][ap] + 1;
            if (nsum <= K) {
                nap = ap;
                if (f[nlcp][nsum][nap] == 0x3f3f3f3f) {
                    f[nlcp][nsum][nap] = f[lcp][sum][ap] + 1;
                    pre[nlcp][nsum][nap] = make_tuple(lcp, sum, ap, false);
                    miyu.push(Node{nlcp, nsum, nap});
                }
            }
        }
        fout << "Impossible\n";
    }
}
void test_case() {
    fin >> N >> K >> s;
    if (tid <= 3) {
        solution1::solve();
        return;
    }
    if (tid <= 6) {
        solution2::solve();
        return;
    }
    if (tid <= 9) {
        solution3::solve();
        return;
    }
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    ui t;
    fin >> tid >> t;
    while (t--) {
        test_case();
    }
}

