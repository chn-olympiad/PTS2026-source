#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;

void init(int c, int t) {}

const int kn = 20;
int id[kn][kn];

const int km = 160;
using info = bitset<km>;
info b[km];

int estimate(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    if (k % 2 == 0) {
        int ans = n * (n - 1) / 2;
        if (k * (k - 1) / 2 % 2 == 0 && ans % 2 != m % 2)
            --ans;
        return ans;
    } else {
        vector<int> d(n);
        for (int i : u)
            d[i - 1] ^= 1;
        for (int i : v)
            d[i - 1] ^= 1;
        rep (i, 0, n - 1)
            if (d[i] != ((n - 1) % 2))
                d[i] = n - 2;
            else
                d[i] = n - 1;
        if (k * (k - 1) / 2 % 2 == 0 && accumulate(begin(d), end(d), 0) / 2 % 2 != m % 2)
            *max_element(begin(d), end(d)) -= 2;
        int ans = accumulate(begin(d), end(d), 0) / 2;
        int mn = *min_element(begin(d), end(d));
        if (mn < n - 1 && count(begin(d), end(d), n - 1) > mn)
            ans -= 2;
        return ans;
    }
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    int ans = estimate(n, m, k, p, u, v);
    report(ans);
    if (k == 3) {
        vector<vector<int>> vis(n + 1, vector<int>(n + 1));
        rep (i, 0, m - 1)
            vis[u[i]][v[i]] = 1;
        rep (i, 1, n - 1)
            rep (j, i + 1, n - 1)
                if (!vis[i][j]) {
                    invert({i, j, n});
                    vis[i][n] ^= 1, vis[j][n] ^= 1;
                }
        vector<int> pos;
        rep (i, 1, n - 1)
            if (!vis[i][n])
                pos.push_back(i);
        for (int i = 0; i <= sz(pos) - 2; i += 2)
            invert({pos[i], pos[i + 1], n});
        return;
    }
    // // if (n > 8)
    //     return;
    // int num = 0;
    // rep (u, 1, n)
    //     rep (v, u + 1, n)
    //         id[u][v] = num++;
    // rep (i, 0, num - 1)
    //     b[i].reset();
    // vector<info> c;
    // vector<int> masks;
    // int rk = 0;
    // rep (mask, 0, (1 << n) - 1) {
    //     if (__builtin_popcount(mask) != k)
    //         continue;
    //     info x;
    //     rep (u, 1, n)
    //         rep (v, u + 1, n)
    //             if ((mask & (1 << (u - 1))) && (mask & (1 << (v - 1))))
    //                 x[id[u][v]] = true;
    //     info x0 = x;
    //     rep (i, 0, num - 1)
    //         if (x[i]) {
    //             if (b[i][i])
    //                 x ^= b[i];
    //             else {
    //                 b[i] = x;
    //                 ++rk;
    //                 c.push_back(x0);
    //                 break;
    //             }
    //         }
    // }
    // cerr << "rk: " << rk << "\n";
    // info x;
    // rep (i, 0, m - 1)
    //     x[id[u[i]][v[i]]] = true;
    // // rep (i, 0, num - 1)
    // //     if (!x[i])
    // //         x ^= b[i];
    // // report(x.count());
    // int ans = 0;
    // info best;
    // auto dfs = [&](auto dfs, int i, info x) -> void {
    //     if (i == sz(c)) {
    //         if (ans < x.count()) {
    //             ans = x.count();
    //             best = x;
    //         }
    //         return;
    //     }
    //     dfs(dfs, i + 1, x);
    //     dfs(dfs, i + 1, x ^ c[i]);
    // };
    // dfs(dfs, 0, x);
    // report(ans);
    // cerr << "ans: " << ans << "\n";
    // cerr << "estimate: " << estimate(n, m, k, p, u, v) << "\n";
    // cerr << "best: \n";
    // rep (i, 1, n) {
    //     rep (j, 1, n)
    //         cerr << (j <= i ? 0 : best[id[i][j]]);
    //     cerr << "\n";
    // }
    // assert(ans == estimate(n, m, k, p, u, v));
    // report(estimate(n, m, k, p, u, v));
}