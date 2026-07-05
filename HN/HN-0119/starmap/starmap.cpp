#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

int C = 0, T = 0;
void init(int c, int t) {
    C = c, T = t;
}

const int MAXN = 505;
bool vis[MAXN][MAXN];

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    memset(vis, false, sizeof(vis));
    int x = k * (k - 1) / 2;
    if (x & 1) {
        report(n * (n - 1) / 2);
        return;
    }

    int cnt = 0;
    for (int i = 0; i < m; ++i) {
        if (!vis[u[i]][v[i]]) ++cnt;
        vis[u[i]][v[i]] = true;
    }

    int ans = n * (n - 1) / 2;
    if (ans % 2 == cnt % 2) {
        report(ans);
    } else {
        report(ans - 1);
    }
}