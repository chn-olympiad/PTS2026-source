#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
#define rep(i, l, r, ...) for (int i = int(l), ##__VA_ARGS__; i <= int(r); ++i)
#define per(i, r, l, ...) for (int i = int(r), ##__VA_ARGS__; i >= int(l); --i)
#define ep emplace
#define eb emplace_back
#define SZ(x) int((x).size())
#define fi first
#define se second
#define mid (((r) + (l)) >> 1)
typedef vector<int> vi;
void init(int c, int t) {
    return;
}
struct node {
    int x, y, z;
};
void starmap(int n, int m, int k, int p, vi u, vi v) {
    if (k != 3)
        return report(m);
    queue<node> q;
    vector<node> ansq;
    vector<vector<int>> e(n, vector<int>(n));
    rep(i, 0, m - 1) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    rep(i, 0, n - 1) rep(j, i + 1, n - 1) rep(k, j + 1, n - 1) q.push({i, j, k});
    int ans = m;
    while (SZ(q)) {
        int x = q.front().x, y = q.front().y, z = q.front().z;
        q.pop();
        if (e[x][y] + e[y][z] + e[z][x] > 1)
            continue;
        ans += 3 - (e[x][y] + e[y][z] + e[z][x]), e[x][y] ^= 1, e[y][x] ^= 1, e[y][z] ^= 1, e[z][y] ^= 1, e[z][x] ^= 1, e[x][z] ^= 1;
        ansq.push_back({x, y, z});
        if (!e[x][y]) {
            rep(i, 0, n - 1) if (e[x][y] + e[y][i] + e[i][x] <= 1) q.push({x, y, i});
        } else if (!e[y][z]) {
            rep(i, 0, n - 1) if (e[y][z] + e[z][i] + e[i][y] <= 1) q.push({y, z, i});
        } else if (!e[z][x]) {
            rep(i, 0, n - 1) if (e[z][x] + e[x][i] + e[i][z] <= 1) q.push({z, x, i});
        }
    }
    report(ans);
    for (node x : ansq)
        invert({x.x, x.y, x.z});
}
