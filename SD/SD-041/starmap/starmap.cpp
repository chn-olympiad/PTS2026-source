#include <bits/stdc++.h>
#include <cassert>
#include "starmap.h"
#ifdef LOCAL
#define debug(...) fprintf(stderr, __VA_ARGS__)
#else
#define debug(...) ((void)0)
#endif

#define FOR(i, a, b) for (ui i = a; i <= (b); ++i)
#define REP(i, a, b) for (ui i = a; i < (b); ++i)
#define RFOR(i, a, b) for (ui i = (a) + 1; i-- > (b); )
#define RREP(i, a, b) for (ui i = a; i > (b); --i)

using namespace std;
using namespace literals;
using uc = unsigned char;
using ui = unsigned int;
using i64 = long long;
using u64 = unsigned long long;

ui tid, tc;

void init(int c, int t) {
    tid = c;
    tc = t;
}

ui popcount(ui n) {
    return __builtin_popcount(n);
}
ui popcount(u64 n) {
    return __builtin_popcountll(n);
}
bitset<(1 << 28)> vis;
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    // if (tid > 2) {
        // return;
    // }
    // vector<u64> alt;
    // vector<vector<ui>> eid(n, vector<ui>(n));
    // ui tot = 0;
    // for (int i = 0; i < n; ++i) {
        // for (int j = i + 1; j < n; ++j) {
            // eid[i][j] = tot++;
        // }
    // }
    // REP(i, 0, 1u << n) {
        // if (popcount(i) == (ui)k) {
            // ui state{};
            // for (int j = 0; j < n; ++j) {
                // if (i >> j & 1) {
                    // for (int k = j + 1; k < n; ++k) {
                        // if (i >> k & 1) {
                            // state ^= 1u << eid[j][k];
                        // }
                    // }
                // }
            // }
            // alt.push_back(state);
        // }
    // }
    // ui first{};
    // for (int i = 0; i < m; ++i) {
        // first |= 1u << eid[u[i]][v[i]];
    // }
    // queue<ui> miyu;
    // auto push = [&](ui s) {
        // if (vis.test(s)) {
            // return;
        // }
        // vis.flip(s);
        // miyu.push(s);
    // };
    // push(first);
    // ui cnt = 0, ans = 0;
    // while (!miyu.empty()) {
        // ++cnt;
        // if (cnt % 100000 == 0) {
            // debug("%u\n", cnt);
        // }
        // first = miyu.front();
        // miyu.pop();
        // ans = max(ans, popcount(first));
        // for (ui v : alt) {
            // push(first ^ v);
        // }
    // }
    // debug("cnt=%u\n", cnt);
    // report(ans);
    vector<vector<uc>> graph(n, vector<uc>(n));
    for (int i = 0; i < m; ++i) {
        graph[--u[i]][--v[i]] = 1;
    }
    if (k == 3) {
        vector<array<ui, 3>> op;
        auto arona = [&](ui a, ui b, ui c) {
            if (a > b) swap(a, b);
            if (a > c) swap(a, c);
            if (b > c) swap(b, c);
            graph[a][b] ^= 1;
            graph[a][c] ^= 1;
            graph[b][c] ^= 1;
            op.push_back({a, b, c});
        };
        for (int i = 0; i < n; ++i) {
            vector<int> alt;
            for (int j = 0; j < n; ++j) {
                if (i != j && !graph[min(i, j)][max(i, j)]) {
                    alt.push_back(j);
                }
            }
            for (ui j = 1; j < alt.size(); j += 2) {
                arona(i, alt[j - 1], alt[j]);
            }
        }
        ui ans = 0;
        for (int i = 0; i < n; ++i) {
            ans += ui(count(graph[i].begin(), graph[i].end(), uc(1)));
        }
        report(ans);
        for (auto [a, b, c] : op) {
            invert(vector<int>{a + 1, b + 1, c + 1});
        }
    }
}
