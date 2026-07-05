#include <algorithm>
#include <iostream>

const int N = 207;
#define imposs() do{std::cout<<"Impossible\n";return;}while(0)

int n, k;
char str[N];
char ans[N];

inline bool attempt(int m) {
    ans[m + 1] = '\0';
    for(int mask = 0; mask < (1 << m); ++mask) {
        for(int j = 0; j < m; ++j) {
            ans[j + 1] = (mask >> j & 1) ? '1' : '0';
        }
        int cnt = 0, match = 0;
        for(int i = 1; i <= m; ++i) {
            int less = 0;
            for(int j = i; j <= m; ++j) {
                int t = j - i + 1;
                if(!less && t <= n) {
                    if(ans[j] < str[t]) less = 1;
                    if(ans[j] > str[t]) break;
                }

                if(t >= n && !less) { match = 1; break; }
                ++cnt;
                if(cnt > k) break;
            }
            if(cnt > k) break;
        }
        if(cnt == k && match) return 1;
    }
    return 0;
}

inline void solve0() {
    for(int len = 1; len <= 15; ++len) {
        if(attempt(len)) {
            std::cout << (ans + 1) << "\n";
            return ;
        }
    }
    imposs();
}

inline int calc(int m) {
    if(m < n)
        return m * (m + 1) / 2;
    return n * (n - 1) / 2 + (m - n + 1) * (n - 1);
}

const int K = 2007;
int dp[K][2]; std::pair<int, int> from[K][2];
inline void solve1() {
    // all s_i =0
    // at lease once occured
    auto upd = [&](auto& x, auto&& y, auto& z, auto&& w) { if(y < x) x = y, z = w; };
    for(int i = 0; i < K; ++i) dp[i][0] = dp[i][1] = 1e9;
    dp[0][0] = 0;
    for(int i = 1; i <= k; ++i) {
        int t = calc(i);
        if(t > k) break;
        if(i < n) {
            for(int j = 0; j+t <= k; ++j) {
                upd(dp[j+t][0], dp[j][0] + i + 1, from[j+t][0], std::make_pair(j, i));
            }
        } else {
            for(int j = 0; j+t <= k; ++j) {
                upd(dp[j+t][1], dp[j][1] + i + 1, from[j+t][1], std::make_pair(-j, i));
                upd(dp[j+t][1], dp[j][0] + i + 1, from[j+t][1], std::make_pair(j, i));
            }
        }
    }
    if(dp[k][1] == 1e9) imposs();
    int m = 0; auto push = [&](int x, char c) { while(x--) ans[++m] = c; ans[++m] = '1'; };
    int p = 1;
    while(k) {
        auto [fr, ze] = from[k][p];
        push(ze, '0');
        if(fr > 0) k = fr, p = 0;
        else k = -fr, p = 1;
    }
    ans[m] = '\0';
    std::cout << (ans + 1) << "\n";
}

inline void solve2() {
    imposs();
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
    int c, t; std::cin >> c >> t;
    c = (c - 1) / 3;
    while(t--) {
        std::cin >> n >> k >> (str + 1);
        if(c <= 0) solve0();
        if(c == 1) solve1();
        if(c >= 2) solve2();
    }
}
