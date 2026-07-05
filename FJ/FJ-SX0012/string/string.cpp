#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const int MAXN = 250 + 10;

namespace bruteforce {

    int n, m;

    void solve() {
        scanf("%d%d", &n, &m); string s;
        cin >> s;
        for (int i = 1; i <= 15; i++) {
            for (int S = 0; S < 1 << i; S++) {
                string t;
                for (int j = 0; j < i; j++) t += (S >> j & 1) ? '1' : '0';
                int cnt = 0;
                for (int j = 0; j < i; j++) {
                    for (int k = 1; k <= i - j; k++) {
                        if (t.substr(j, k) < s) cnt++;
                    }
                }
                if (cnt == m) return cout << t << endl, void();
            }
        }
        puts("Impossible");
    }

}

namespace allzero {

    const int MAXN = 2e3 + 10;

    int n, m, dp[MAXN][2];

    inline 
    void solve() {
        scanf("%d%d%*s", &n, &m);
        dp[0][0] = 0, dp[0][1] = 1e9;
        if (n == 1) return puts("Impossible"), void();
        for (int i = 1; i <= m; i++) {
            dp[i][0] = dp[i][1] = 1e9;
            for (int j = 1; ; j++) {
                int x = 0;
                if (j < n) x = j * (j + 1) / 2;
                else x = j * (n - 1) - (n - 1) * (n - 2) / 2;
                if (x > i) break;
                if (j < n) {
                    dp[i][0] = min(dp[i][0], dp[i - x][0] + j + 1);
                    dp[i][1] = min(dp[i][1], dp[i - x][1] + j + 1);
                } else {
                    dp[i][1] = min(dp[i][1], dp[i - x][0] + j + 1);
                    dp[i][1] = min(dp[i][1], dp[i - x][1] + j + 1);
                }
            }
        }
        if (dp[m][1] >= 1e9) return puts("Impossible"), void();
        for (int i = m, f = 1; i; ) {
            for (int j = 1; ; j++) {
                int x = 0;
                if (j < n) x = j * (j + 1) / 2;
                else x = j * (n - 1) - (n - 1) * (n - 2) / 2;
                if (x > i) break;
                if (j < n) {
                    if (dp[i][f] == dp[i - x][f] + j + 1) {
                        i -= x;
                        for (int k = 0; k < j; k++) putchar('0');
                        if (i) putchar('1'); break;
                    }
                } else if (f) {
                    if (dp[i][1] == dp[i - x][1] + j + 1) {
                        i -= x;
                        for (int k = 0; k < j; k++) putchar('0');
                        if (i) putchar('1'); break;
                    }
                    if (dp[i][1] == dp[i - x][0] + j + 1) {
                        i -= x, f = 0;
                        for (int k = 0; k < j; k++) putchar('0');
                        if (i) putchar('1'); break;
                    }
                }
            }
        }
        puts("");
    }

}

int c, T;

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    for (scanf("%d%d", &c, &T); T--; ) {
        if (c <= 3) bruteforce::solve();
        else if (c <= 6) allzero::solve();
    }
}

/*
g++ ./string.cpp -o string -O2 -std=c++14
./string

*/