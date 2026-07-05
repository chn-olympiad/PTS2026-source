#include<iostream>
using namespace std;
const int N = 310;
const int M = 3010;
const int INF = 0x3f3f3f3f;

int T, c, n, k;
int s[N];

namespace baoli {
    void work() {
        int S = 0;
        for(int i = 1; i <= n; i++) S = S << 1 | s[i];
        for(int len = n; len <= 15; len++) {
            for(int i = 0; i < (1 << len); i++) {
                int cnt = 0, cnt1 = 0;
                for(int j = 1; j <= len; j++) {
                    for(int k = j; k <= j + n - 2 && k <= len; k++) {
                        int x = i >> (j - 1) & (1 << k - j + 1) - 1;
                        x <<= (j + n - 1) - k;
                        if(x <= S) ++cnt;
                    }
                    for(int k = j + n - 1; k <= len; k++) {
                        int x = i >> (k - n) & (1 << n) - 1;
                        if(x < S) ++cnt;
                        if(k == j + n - 1 && x == S) ++cnt1;
                    }
                }
                if(cnt == k && cnt1) {
                    for(int j = len - 1; j >= 0; j--) cout << (i >> j & 1);
                    cout << '\n';
                    return;
                }
            }
        }
        cout << "Impossible\n";
    }
}

namespace B {
    int w[M];
    int f[M][M][2], g[M][M][2];
    void work() {
        for(int i = 1; i <= 2000; i++) {
            if(i < n) w[i + 1] = i * (i + 1) / 2;
            else w[i + 1] = (2 * i - n + 2) * (n - 1) / 2;
        }
        for(int i = 1; i <= 2000; i++) {
            for(int j = 0; j <= 2000; j++) {
                f[i][j][0] = f[i][j][1] = INF;
            }
        }
        f[1][0][0] = 0;
        for(int i = 2; i <= 2000; i++) {
            for(int j = 0; j + w[i] <= k; j++) {
                if(f[i - 1][j][0] + i < f[i][j + w[i]][0]) {
                    f[i][j + w[i]][0] = f[i - 1][j][0] + i;
                    g[i][j + w[i]][0] = 1;
                }
                if(f[i - 1][j][1] + i < f[i][j + w[i]][1]) {
                    f[i][j + w[i]][1] = f[i - 1][j][1] + i;
                    g[i][j + w[i]][1] = 1;
                }
                if(i >= n) {
                    if(f[i - 1][j][0] + i < f[i][j + w[i]][1]) {
                        f[i][j + w[i]][1] = f[i - 1][j][0] + i;
                        g[i][j + w[i]][1] = 1;
                    }
                }
            }
            for(int j = 0; j <= k; j++) {
                if(f[i - 1][j][0] < f[i][j][0]) f[i][j][0] = f[i - 1][j][0], g[i][j][0] = 0;
                if(f[i - 1][j][1] < f[i][j][1]) f[i][j][1] = f[i - 1][j][1], g[i][j][1] = 0;
            }
        }
        if(f[2000][k][1] == INF) { cout << "Impossible\n"; return; }
        for(int i = 2000, j = k, t = 1; i >= 2; i--) {
            if(g[i][j][t]) {
                for(int x = 1; x <= i - 1; x++) cout << 0;
                if(j - w[i] == 0) break;
                else cout << 1;
                j -= w[i];
                if(i >= n) t = 0;
            }
        }
        cout << '\n';
    }
}

// namespace C {
//     bool f[N][M][2]; int g[N][M][2];
//     int w1(int a, int b) {

//     }
//     void work() {
//         for(int i = 0; i < N; i++) {
//             for(int j = 0; j < M; j++) {
//                 f[i][j][0] = f[i][j][1] = 0;
//             }
//         }
//         f[0][0][0] = 1;
//         for(int len = 1; len <= n; len++) {
//             for(int i = 0; i <= len; i++) {
//                 for(int t = 0; t <= k; t++) {
//                     if(f[i][t][0])
//                     for(int j = 1; i + j <= len && t + w1(i, j) <= k; j++) {
//                         if(f[i][t][0]) f[i + j][t + w1(i, j)][0] = 1;
//                     }
//                 }
//             }
//         }
//         cout << "Impossible\n";
//     }
// }

int main() {

    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    cin >> c >> T;
    while(T--) {
        cin >> n >> k;
        for(int i = 1; i <= n; i++) {
            char c; cin >> c; s[i] = (c == '1');
        }
        if(c <= 3) baoli::work();
        else if(c <= 6) B::work();
        // else if(c <= 9) C::work();
        // else if(c <= 12) D::work();
    }

    return 0;
}