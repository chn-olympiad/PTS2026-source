#include "starmap.h"
#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}
std::bitset<505> e[505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for (int i = 0; i <= n; i++) {
        e[i].reset();
    }
    for (int i = 0; i < m; i++) {
        e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    }
    if (k == 3) {
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                // if (e[i][j]) {
                //     continue;
                // }
                // int mn = 91;
                // for (int k = j + 1; k <= n; k++) {
                //     mn = std::min(mn, e[i][j] + e[i][k] + e[j][k]);
                // }
                for (int k = j + 1; k <= n; k++) {
                    if (e[i][j] + e[i][k] + e[j][k] < 2) {
                        e[i][j] = e[i][j] ^ 1, e[j][i] = e[j][i] ^ 1;
                        e[i][k] = e[i][k] ^ 1, e[k][i] = e[k][i] ^ 1;
                        e[j][k] = e[j][k] ^ 1, e[k][j] = e[k][j] ^ 1;
                        // break;
                    }
                }
            }
        }
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            ans += e[i].count();
        }
        ans /= 2;
        // std::cerr << n << ' ' << m << ' ' << k << ' ' << ans << '\n';
        report(ans);
    }
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
}
