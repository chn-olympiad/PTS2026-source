#include <bits/stdc++.h>

using i64 = long long;

namespace SubtaskA {
    void solve() {
        int t;
        std::cin >> t;

        while (t--) {
            int n, k;
            std::string s;
            std::cin >> n >> k >> s;

            bool flag = false;
            for (int len = s.size(); len <= 15 && !flag; len++) {
                for (int mask = 0; mask < 1 << len; mask++) {
                    int ans = 0;
                    bool inc = false;
                    for (int i = 0; i < len; i++) {
                        int lcp = 0;
                        while (i + lcp < len && lcp < s.size() && s[lcp] - '0' == (mask >> (i + lcp) & 1)) {
                            lcp++;
                        }
                        if (lcp == s.size()) inc = true;
                        if (lcp == s.size() || i + lcp == len) {
                            ans += lcp - (lcp == n);
                        } else if (s[lcp] - '0' < (mask >> (i + lcp) & 1)) {
                            ans += lcp;
                        } else {
                            assert(s[lcp] - '0' > (mask >> (i + lcp) & 1));
                            ans += len - i;
                        }
                    }
                    if (ans == k && inc) {
                        flag = true;
                        for (int i = 0; i < len; i++) {
                            std::cout << (mask >> i & 1);
                        }
                        std::cout << "\n";
                        break;
                    }
                }
            }
            if (!flag) {
                std::cout << "Impossible\n";
            }
        }
    }
}

namespace SubtaskBCD {
    constexpr int N = 52, S = 2005;
    bool f[N][N][S][2][2], ch[N][N][S][2][2];
    std::array<int, 5> prev[N][N][S][2][2];

    void solve() {
        int t;
        std::cin >> t;

        while (t--) {
            int n, k;
            std::string s;
            std::cin >> n >> k >> s;

            int p = std::find(s.begin(), s.end(), '1') - s.begin();

            memset(f, 0, sizeof f);
            std::vector<std::array<int, 5>> v;
            v.push_back({0, 0, k, 0, 0});
            v.push_back({0, 0, k, 1, 0});
            f[0][0][k][0][0] = f[0][0][k][1][0] = true;

            bool flag = false;
            for (int len = 1; len < S && !flag; len++) {
                std::vector<std::array<int, 5>> nv;
                for (auto arr : v) {
                    { // 0
                        auto [c0, c1, rk, cur, inc] = arr;
                        // std::cerr << len << " " << c0 << " " << c1 << " " << rk << " " << cur << " " << inc << " \n";
                        if (!cur) {
                            c0++;
                            c0 = std::min(c0, N - 1);
                        } else {
                            c0 = 1;
                            cur = 0;
                        }
                        if (c0 == p && c1 >= n - p) inc = 1;

                        int lcp = std::min(p, c0);
                        if (p == lcp && c0 == lcp) lcp += std::min(n - p, c1);

                        if (lcp < n && lcp >= p) {
                            rk -= len;
                        } else if (lcp == n) {
                            rk -= n - 1;
                        } else {
                            rk -= c0;
                        }

                        // std::cerr << len << " " << c0 << " " << c1 << " " << rk << " " << cur << " " << inc << " ?\n";
                        if (rk >= 0) {
                            if (!f[c0][c1][rk][cur][inc]) {
                                nv.push_back({c0, c1, rk, cur, inc});
                                f[c0][c1][rk][cur][inc] = 1;
                                prev[c0][c1][rk][cur][inc] = arr;
                                ch[c0][c1][rk][cur][inc] = 0;
                            }
                        }
                    }
                    { // 1
                        auto [c0, c1, rk, cur, inc] = arr;
                        if (cur) {
                            c1++;
                            c1 = std::min(c1, N - 1);
                        } else {
                            c1 = 1;
                            cur = 1;
                        }

                        if (p == 0) {
                            if (c1 == n) inc = 1;
                            if (c1 < n) rk -= len;
                            else rk -= n - 1; 
                        }
                        // std::cerr << len << " " << c0 << " " << c1 << " " << rk << " " << cur << " " << inc << " !\n";

                        if (rk >= 0) {
                            if (!f[c0][c1][rk][cur][inc]) {
                                nv.push_back({c0, c1, rk, cur, inc});
                                f[c0][c1][rk][cur][inc] = 1;
                                prev[c0][c1][rk][cur][inc] = arr;
                                ch[c0][c1][rk][cur][inc] = 1;
                            }
                        }
                    }
                }
                v = std::move(nv);

                for (auto [c0, c1, rk, cur, inc] : v) {
                    if (inc && rk == 0) {
                        flag = true;
                        std::vector<int> s;
                        for (int i = 0; i < len; i++) {
                            std::cout << ch[c0][c1][rk][cur][inc];
                            auto arr = prev[c0][c1][rk][cur][inc];
                            c0 = arr[0], c1 = arr[1], rk = arr[2], cur = arr[3], inc = arr[4];
                        }
                        std::cout << "\n";
                        break;
                    }
                }
            }
            
            if (!flag) {
                std::cout << "Impossible\n";
            }
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    int c;
    std::cin >> c;

    if (1 <= c && c <= 3) SubtaskA::solve();
    else if (4 <= c && c <= 12) SubtaskBCD::solve();

    return 0;
}