#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

int subid, T;

void init(int c, int t) {
    subid = c, T = t;
    return;
}

void starmap(int n, int m, int k, int p, vector<int> u,
    vector<int> v) {
    vector<vector<bool>> e(n, vector<bool> (n));
    vector<int> deg(n), deg2(n);
    for (int i = 0; i < m; i++) {
        u[i]--, v[i]--;
        e[u[i]][v[i]] = 1;
        e[v[i]][u[i]] = 1;
        deg2[u[i]] ^= 1, deg2[v[i]] ^= 1;
    }
    int ans = n * (n - 1) / 2, cnt = 0;
    for (int i = 0; i < n; i++) {
        if ((n - 1 & 1) != deg2[i]) {
            cnt++;
        }
    }
    ans -= cnt / 2;
    report(ans);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (!e[i][j]) {
                deg[i]++, deg[j]++;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        while (deg[i] >= 2) {
            int u = -1;
            for (int j = 0; j < n; j++) {
                if (j == i || e[i][j]) {
                    continue;
                }
                u = j;
                break;
            }
            int v = -1;
            for (int j = u + 1; j < n; j++) {
                if (j == i || e[i][j]) {
                    continue;
                }
                v = j;
                break;
            }
            invert({i + 1, u + 1, v + 1});
            e[i][u] = e[u][i] = e[i][v] = e[v][i] = 1;
            deg[i] -= 2, deg[u]--, deg[v]--;
            if (e[u][v]) {
                e[u][v] = e[v][u] = 0;
                deg[u]++, deg[v]++;
            } else {
                e[u][v] = e[v][u] = 1;
                deg[u]--, deg[v]--;
            }
        }
    }
}
