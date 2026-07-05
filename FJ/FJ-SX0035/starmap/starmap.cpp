#include <bits/stdc++.h>
#include "starmap.h"

int C, T;

void init(int c, int t) {
    C = c, T = t;
}

const int N = 505;

int fl[N][N], deg[N];

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if (C != 5 && C != 6 && C != 7) {
        report(n * (n - 1) >> 1);
        return;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            fl[i][j] = 0;
        }
    }
    for (int i = 1; i <= n; i++) {
        deg[i] = 0;
    }
    for (int i = 0; i < m; i++) {
        fl[u[i]][v[i]] = fl[v[i]][u[i]] = 1;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) if (i != j) {
            deg[i] += !fl[i][j];
        }
    }
    std::vector<std::vector<int>> vc;
    while (true) {
        int p = 0;
        for (int i = 1; i <= n; i++) if (deg[i] > deg[p]) p = i;
        if (deg[p] <= 1) break;
        // std::cerr << deg[p] << "\n";
        int lst = 0;
        for (int i = 1; i <= n; i++) if (i != p && !fl[p][i]) {
            if (!lst) {
                lst = i;
                continue;
            }
            std::vector<int> tmp{i, lst, p};
            vc.emplace_back(tmp);
            fl[p][lst] = fl[p][i] = fl[lst][p] = fl[i][p] = 1;
            deg[p] -= 2;
            if (!fl[lst][i]) {
                fl[lst][i] = fl[i][lst] = 1;
                deg[lst] -= 2, deg[i] -= 2;
            } else {
                fl[lst][i] = fl[i][lst] = 0;
            }
            lst = 0;
        }
    }
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            cnt += fl[i][j];
            // std::cerr << fl[i][j] << " \n"[j == n];
        }
    }
    report(cnt);
    for (auto i : vc) invert(i);
}

/*

0 1
4 0 3 500

*/