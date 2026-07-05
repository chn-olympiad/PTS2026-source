#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) { }

const int N = 18;

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    bitset<N * N> g;
    for (int i = 0; i < m; i++) u[i]--, v[i]--, g[u[i] * n + v[i]] = 1;
    vector<tuple<vector<int>, bitset<N * N>, bool>> pts, best;
    for (int S = 0; S < 1 << n; S++)
        if (__builtin_popcount(S) == k) {
            vector<int> ver;
            for (int i = 0; i < n; i++)
                if (S >> i & 1)
                    ver.push_back(i + 1);
            bitset<N * N> cur;
            for (int i = 0; i < n; i++)
                if (S >> i & 1)
                    for (int j = i + 1; j < n; j++)
                        if (S >> j & 1)
                            cur[i * n + j] = 1;
            pts.emplace_back(ver, cur, 0);
        }
    int cnt = 0;
    set<int> usedps;
    int bestc = 0;
    for (int tim = 0; tim < 300; tim++)
    for (double T = 1000; T >= 1; T *= 0.997) {
        int ps;
        if (cnt == p) ps = *usedps.lower_bound(rand() % *usedps.rbegin());
        else ps = rand() % pts.size();
        auto& [ver, bt, used] = pts[ps];
        int curans = g.count();
        // cerr << exp(-curans/T) << endl;
        if ((g ^ bt).count() >= curans || 1.0 * rand() / RAND_MAX <= exp(-curans/T)) {
            used ^= 1;
            if (usedps.count(ps)) usedps.erase(ps), cnt--;
            else usedps.insert(ps), cnt++;
            g ^= bt;
        }
        if (g.count() > bestc) {
            bestc = g.count();
            best = pts;
        }
    }
    // while (1) {
    //     bool found = 0;
    //     for (auto&& [ver, bt] : pts) {
    //         if ((g ^ bt).count() >= g.count() && !ans.count(ver)) {
    //             g ^= bt;
    //             ans.insert(ver);
    //             found = 1;
    //         }
    //     }
    //     if (!found) break;
    // }
    // cerr << g.count() << endl;
    report(bestc);
    for (auto&& [ver, bt, used] : best) if (used) invert(ver);
}

/*
为什么没有n<=6？？？
为什么没有n<=6？？？
为什么没有n<=6？？？
为什么没有n<=6？？？
为什么没有n<=6？？？
为什么没有n<=6？？？
只会O(2^C(n,k)*poly(n))

模拟退火？
不可做
为什么好多都是153？

cj hh hyhlj
nr nr hybxr
lsbxs gbbsr
sdtt tzbbykn
*/