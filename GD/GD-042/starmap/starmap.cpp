#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int cid;

void init(int c, int t) {
    cid = c;
    return;
}
bool f[510][510];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if (k == 3) {
        memset(f, 0, sizeof f);
        vector<int> deg(n + 1);
        for (int i = 0; i < m; i++) deg[u[i]]++, deg[v[i]]++, f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
        vector<vector<int>> opt;
        int now = m;
        auto dfs = [&](auto &&self, int u) -> void {
            int lst = -1;
            for (int v = 1; v <= n; v++) if (v != u) {
                if (lst != -1 && f[u][lst]) lst = -1;
                if (!f[u][v]) {
                    if (lst == -1) lst = v;
                    else {
                        f[u][lst] = f[lst][u] = 1;
                        f[u][v] = f[v][u] = 1;
                        deg[u] += 2;
                        deg[lst]++, deg[v]++;
                        now += 2;
                        opt.push_back({u, v, lst});
                        if (f[lst][v] == 1) {
                            f[lst][v] = f[v][lst] = 0;
                            deg[lst]--, deg[v]--;
                            now--;
                        } else {
                            f[lst][v] = f[v][lst] = 1;
                            deg[lst]++, deg[v]++;
                            now++;
                        }
                        if (deg[lst] <= n - 3) self(self, lst);
                        if (deg[v] <= n - 3) self(self, v);
                    }
                }
            }
        };
        for (int i = 1; i <= n; i++) if (deg[i] <= n - 3) {
            dfs(dfs, i);
        }
        report(now);
        for (auto x : opt) invert(x);
        return ;
    }
    // 贪心真的对吗？
    // 不对
    // 怎么回事呢
    // {
    //     memset(f, 0, sizeof f);
    //     for (int i = 0; i < m; i++) f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
    //     vector<vector<int>> opt;
    //     int now = m;
    //     for (int i = 1; i <= p; i++) {
    //         int mx = 0, mxs = 0;
    //         for (int s = 0; s < (1 << n); s++) if (__builtin_popcount(s) == k) {
    //             int num = 0;
    //             for (int u = 1; u <= n; u++) if (s & (1 << (u - 1))) {
    //                 for (int v = u + 1; v <= n; v++) if (s & (1 << (v - 1))) {
    //                     if (f[u][v]) num--;
    //                     else num++;
    //                 }
    //             }
    //             if (num > mx) {
    //                 mx = num, mxs = s;
    //             }
    //         }
    //         if (!mx) {
    //             cerr << "";
    //         }
    //         if (mx) {
    //             now += mx;
    //             vector<int> o;
    //             for (int u = 1; u <= n; u++) if (mxs & (1 << (u - 1))) {
    //                 o.push_back(u);
    //             }
    //             opt.push_back(o);
    //             for (int u = 1; u <= n; u++) if (mxs & (1 << (u - 1))) {
    //                 for (int v = u + 1; v <= n; v++) if (mxs & (1 << (v - 1))) {
    //                     f[u][v] ^= 1;
    //                     f[v][u] ^= 1;
    //                 }
    //             }
    //         }
    //     }
    //     // 明明努力了这么多次
    //     // 梦还是要结束了吗
    //     report(now);
    //     for (auto x : opt) invert(x);
    //     return ;
    // }
    if (n <= 8) {
        // 写不完了
    }
    // 我不想醒来
}
