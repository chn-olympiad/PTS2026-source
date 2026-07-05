#include "starmap.h"
#include <cstdio>
using namespace std;

int g[510][510], deg[510];

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if (k % 4 == 2) {
        report(n * (n - 1) / 2);
    } else if (k % 4 == 0) {
        report(n * (n - 1) / 2 - (n * (n - 1) / 2 - m) % 2);
    } else if (k % 4 == 3) {
        vector<int> deg(n, 0);
        for (int i = 0; i < m; i++) {
            deg[u[i] - 1] ^= 1;
            deg[v[i] - 1] ^= 1;
        }
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (deg[i] != (n - 1) % 2) {
                ++cnt;
            }
        }
        cnt /= 2;
        report(n * (n - 1) / 2 - cnt);
    } else if (k % 4 == 1) {
        vector<int> deg(n, 0);
        for (int i = 0; i < m; i++) {
            deg[u[i] - 1] ^= 1;
            deg[v[i] - 1] ^= 1;
        }
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (deg[i] != (n - 1) % 2) {
                ++cnt;
            }
        }
        cnt /= 2;
        if (cnt == 0 && (n * (n - 1) / 2 - m) % 2 == 1) {
            report(n * (n - 1) / 2 - 3);
        } else {
            report(n * (n - 1) / 2 - cnt - (n * (n - 1) / 2 - cnt - m) % 2);
        }
    }
    if (k == 2) {
        for (int i = 1; i <= n; i++) {
            deg[i] = 0;
            for (int j = 1; j <= n; j++) {
                g[i][j] = 0;
            }
        }
        for (int i = 0; i < m; i++) {
            g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
            ++deg[u[i]];
            ++deg[v[i]];
        }
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (g[i][j] == 0) {
                    invert(vector<int>{i, j});
                }
            }
        }
    } else if (k == 3) {
        for (int i = 1; i <= n; i++) {
            deg[i] = 0;
            for (int j = 1; j <= n; j++) {
                g[i][j] = 0;
            }
        }
        for (int i = 0; i < m; i++) {
            g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
            ++deg[u[i]];
            ++deg[v[i]];
        }
        while (true) {
            bool flag = false;
            for (int i = 1; i <= n; i++) {
                if (deg[i] <= n - 3) {
                    flag = true;
                    int a = -1, b = -1;
                    for (int j = 1; j <= n; j++) {
                        if (i != j && g[i][j] == 0) {
                            if (a == -1) {
                                a = j;
                            } else {
                                b = j;
                                break;
                            }
                        }
                    }
                    invert(vector<int>{i, a, b});
                    deg[i] += 2;
                    deg[a]++;
                    deg[b]++;
                    g[i][a] ^= 1;
                    g[a][i] ^= 1;
                    g[i][b] ^= 1;
                    g[b][i] ^= 1;
                    deg[a] -= g[a][b];
                    deg[b] -= g[b][a];
                    g[a][b] ^= 1;
                    g[b][a] ^= 1;
                    deg[a] += g[a][b];
                    deg[b] += g[b][a];
                    break;
                }
            }
            if (!flag) {
                break;
            }
        }
    }
    // vector<int> tmp;
    // for (int i = 1; i <= k; i++) {
    //     tmp.push_back(i);
    // }
    // invert(tmp);
}
