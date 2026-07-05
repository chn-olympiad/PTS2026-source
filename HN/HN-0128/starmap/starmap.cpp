#include "starmap.h"

const int N = 510;

bool f[N][N];

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    for (int i = 0; i < m; i++) {
        f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
    }
    std::vector<std::vector<int> > opt;
    for (int i = 1; i <= n; i++) {
        if (n - i + 1 < k) break;
        std::vector<int> vex = {i};
        for (int j = i + 1; j <= n; j++) {
            if (!f[i][j]) vex.push_back(j);
            if (vex.size() == k) {
                opt.push_back(vex);
                for (int x = 0; x < k; x++) {
                    for (int y = 0; y < k; y++) {
                        if (x != y) f[vex[x]][vex[y]] ^= 1;
                    }
                }
                vex = {i};
            }
        }
        if (2 * vex.size() > k + 1) {
            for (int j = i + 1; vex.size() < k; vex.push_back(j), j++);
            opt.push_back(vex);
            for (int x = 0; x < k; x++) {
                for (int y = 0; y < k; y++) {
                    if (x != y) f[vex[x]][vex[y]] ^= 1;
                }
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) ans += f[i][j], f[i][j] = 0;
    report(ans / 2);
    for (auto x : opt) invert(x);
}