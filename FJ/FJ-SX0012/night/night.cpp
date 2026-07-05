#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const int MAXN = 250 + 10;

namespace bruteforce {

    deque<int> a, b; vector<int> ans;

    inline 
    bool dfs() {
        if (a.size() == b.size()) return a == b;
        int x = a[0], y = a[1];
        a.pop_front(), a.pop_front(), a.push_back(x ^ y);
        ans.emplace_back(1);
        if (dfs()) return 1; ans.pop_back();
        a.pop_back(), a.push_front(y), a.push_front(x);
        x = a.end()[-1], y = a.end()[-2];
        a.pop_back(), a.pop_back(), a.push_front(x ^ y);
        ans.emplace_back(2);
        if (dfs()) return 1; ans.pop_back();
        a.pop_front(), a.push_back(y), a.push_back(x);
        return 0;
    }

    int n, m;

    void solve() {
        scanf("%d%d", &n, &m), a.resize(n), b.resize(m);
        for (int &x : a) scanf("%d", &x);
        for (int &x : b) scanf("%d", &x);
        ans.clear();
        if (!dfs()) puts("No");
        else {
            puts("Yes");
            for (int _ : ans) printf("%d ", _); puts("");
        }
    }

}

namespace smallm {

    int n, m, a[MAXN], b[MAXN];

    int f[MAXN][MAXN][MAXN], p[MAXN][MAXN][MAXN];
    
    int dp[MAXN][MAXN][2]; tuple<int, int, int> pre[MAXN][MAXN][2];

    inline 
    void construct(int x, int y, int z, int op) { // (x,y)->(z,0), reverse?
        for (; ; ) {
            if (x == z && y == 0) break;
            printf("%d ", p[z][x][y] ^ op);
            if (p[z][x][y] & 1) x -= 2, y++;
            else x++, y -= 2;
        }
    }

    inline 
    void construct_dp(int x, int y, int z) { // (x,y,z)->(1,1,0)
        for (; ; ) {
            if (x == 1 && y == 1 && z == 0) break;
            auto tmp = pre[x][y][z];
            int tx = get<0>(tmp), ty = get<1>(tmp), tz = get<2>(tmp);
            if (x != tx) { // move a
                if (z == tz) construct(x, 0, tx, z ? 3 : 0);
                else construct(0, x, tx, z ? 0 : 3);
            } else { // move b
                if (z == tz) construct(y, 0, ty, z ? 0 : 3);
                else construct(0, y, ty, z ? 3 : 0);
            }
            x = tx, y = ty, z = tz;
        }
        puts("");
    }

    void solve() {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
        for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
        if (m == 1) {
            int x = 0;
            for (int i = 1; i <= n; i++) x ^= a[i];
            if (x != b[1]) puts("No");
            else {
                puts("Yes");
                for (int i = 1; i < n; i++) printf("1 "); puts("");
            }
            return ;
        }
        memset(f, 0, sizeof f), memset(dp, 0, sizeof dp);
        // (x,y)->(i,0)
        for (int i = 1; i <= n; i++) {
            f[i][i][0] = 1;
            for (int _ = 2; _ <= n; _++) {
                for (int j = 0; j <= _; j++) {
                    int k = _ - j;
                    if (j >= 2 && f[i][j - 2][k + 1]) {
                        f[i][j][k] = 1, p[i][j][k] = 1;
                    }
                    if (k >= 2 && f[i][j + 1][k - 2]) {
                        f[i][j][k] = 1, p[i][j][k] = 2;
                    }
                }
            }
        }
     //   puts("f ok");
        // (x,y,ab/ba)->(1,1,0)
        dp[1][1][0] = 1;
        for (int _ = 2; _ <= n; _++) {
            for (int i = 1; i < _; i++) {
                int j = _ - i;
                // move a
                for (int k = 1; k < i; k++) {
                    if (f[k][i][0]) {
                        if (dp[k][j][0]) dp[i][j][0] = 1, pre[i][j][0] = make_tuple(k, j, 0);
                        if (dp[k][j][1]) dp[i][j][1] = 1, pre[i][j][1] = make_tuple(k, j, 1);
                    }
                    if (f[k][0][i]) {
                        if (dp[k][j][1]) dp[i][j][0] = 1, pre[i][j][0] = make_tuple(k, j, 1);
                        if (dp[k][j][0]) dp[i][j][1] = 1, pre[i][j][1] = make_tuple(k, j, 0);
                    }
                }
                // move b
                for (int k = 1; k < j; k++) {
                    if (f[k][j][0]) {
                        if (dp[i][k][0]) dp[i][j][0] = 1, pre[i][j][0] = make_tuple(i, k, 0);
                        if (dp[i][k][1]) dp[i][j][1] = 1, pre[i][j][1] = make_tuple(i, k, 1);
                    }
                    if (f[k][0][j]) {
                        if (dp[i][k][1]) dp[i][j][0] = 1, pre[i][j][0] = make_tuple(i, k, 1);
                        if (dp[i][k][0]) dp[i][j][1] = 1, pre[i][j][1] = make_tuple(i, k, 0);
                    }
                }
            }
        }
    //    puts("dp ok");
        for (int i = 1; i < n; i++) {
            int x = 0, y = 0;
            for (int j = 1; j <= i; j++) x ^= a[j];
            for (int j = i + 1; j <= n; j++) y ^= a[j];
            if (x == b[1] && y == b[2] && dp[i][n - i][0]) return puts("Yes"), construct_dp(i, n - i, 0);
            if (x == b[2] && y == b[1] && dp[n - i][i][1]) return puts("Yes"), construct_dp(n - i, i, 1);
        }
        for (int i = 2; i < n; i++) {
            for (int j = i; j < n; j++) {
                int x = 0, y = 0;
                for (int k = 1; k <= n; k++) {
                    if (i <= k && k <= j) y ^= a[k];
                    else x ^= a[k];
                }
                int tb = j - i + 1, ta = n - tb;
                if (x == b[1] && y == b[2]) {
                    for (int k = 1; k < ta; k++) {
                        if (f[k][i - 1][n - j] && dp[k][tb][0]) {
                            return puts("Yes"), construct(i - 1, n - j, k, 0), construct_dp(k, tb, 0);
                        }
                        if (f[k][n - j][i - 1] && dp[tb][k][1]) {
                            return puts("Yes"), construct(n - j, i - 1, k, 3), construct_dp(tb, k, 1);
                        }
                    }
                }
                if (x == b[2] && y == b[1]) {
                    for (int k = 1; k < ta; k++) {
                        if (f[k][i - 1][n - j] && dp[tb][k][1]) {
                            return puts("Yes"), construct(i - 1, n - j, k, 0), construct_dp(tb, k, 1);
                        }
                        if (f[k][n - j][i - 1] && dp[k][tb][0]) {
                            return puts("Yes"), construct(n - j, i - 1, k, 3), construct_dp(k, tb, 0);
                        }
                    }
                }
            }
        }
        puts("No");
    }

}

namespace B {

    int n, m, a[MAXN], b[MAXN];

    int f[MAXN][MAXN][MAXN], p[MAXN][MAXN][MAXN];
    
    int g[MAXN], dp[MAXN][MAXN];

    inline 
    void construct(int x, int y, int z, int op) { // (x,y)->(z,0), reverse?
        for (; ; ) {
            if (x == z && y == 0) break;
            printf("%d ", p[z][x][y] ^ op);
            if (p[z][x][y] & 1) x -= 2, y++;
            else x++, y -= 2;
        }
    }

    void solve() {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
        for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
        if (m == 1) {
            int x = 0;
            for (int i = 1; i <= n; i++) x ^= a[i];
            if (x != b[1]) puts("No");
            else {
                puts("Yes");
                for (int i = 1; i < n; i++) printf("1 "); puts("");
            }
            return ;
        }
        memset(f, 0, sizeof f), memset(dp, 0, sizeof dp);
        // (x,y)->(i,0)
        for (int i = 1; i <= n; i++) {
            f[i][i][0] = 1;
            for (int _ = 2; _ <= n; _++) {
                for (int j = 0; j <= _; j++) {
                    int k = _ - j;
                    if (j >= 2 && f[i][j - 2][k + 1]) {
                        f[i][j][k] = 1, p[i][j][k] = 1;
                    }
                    if (k >= 2 && f[i][j + 1][k - 2]) {
                        f[i][j][k] = 1, p[i][j][k] = 2;
                    }
                }
            }
        }
        // (0,i)->(?,0)->(0,1)
        for (int i = 1; i <= n; i++) {
            for (int j = 2; j < i; j++) {
                if (f[j][0][i] && f[1][0][j]) g[i] = j;
            }
        }
        dp[3][3] = 1;
        for (int i = 4; i <= m; i++) {
            for (int j = 4; j <= n; j++) {
                if (!dp[i - 1][j - 1]) continue; int x = 0;
                for (int k = j; k <= n; k++) {
                    x ^= a[k];
                    if (x == b[i] && g[k - j + 1]) dp[i][k] = 1;
                }
            }
        }
        if (dp[m][n]) {
            puts("Yes");
            vector<int> tmp;
            for (int i = m, j = n; i > 3; i--) {
                int k = j - 1; 
                for (; k && !dp[i - 1][k]; k--);
                construct(0, j - k, g[j - k], 0);
                tmp.emplace_back(g[j - k]), j = k;
            }
            for (; !tmp.empty(); tmp.pop_back()) {
                construct(0, tmp.back(), 1, 3);
            }
            puts("");
        } else puts("No");
    }

}

int c, T;

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    for (scanf("%d%d", &c, &T); T--; ) {
        if (c <= 2) bruteforce::solve();
        else if (c <= 6) smallm::solve();
        else B::solve();
    }
}

/*
g++ ./night.cpp -o night -O2 -std=c++14
./night

a b c d e f g xxxx ab cd 

x 0
x-2 1
x-4 2
x-3 0
*/