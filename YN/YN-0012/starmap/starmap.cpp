#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;
using ll = long long;

void init(int c, int t) {
    return;
}

mt19937 rng(time(0));
uniform_real_distribution<double> urd(0, 1);
bitset<600> g[600];
vector<vector<int>> op;

int N, M, K, P;
vector<int> d;
int cooling() {
    double t2 = 1e5;
    const double t1 = 1e-9;
    const int tot = K * (K - 1) / 2;
    const double rate = pow(10, 14/(-2.0 * P));
//    const double rate = 0.99;
    op.clear();
//    cerr << rate << '\n';
    for (; t2 > t1; t2 *= rate) {
//            cerr << t2 << '\n';
        if (op.size() == P) {
            break;
        }
        shuffle(d.begin(), d.end(), rng);
        int cnt = 0;
        for (int i = 0; i < K; ++i) {
//            cerr << d[i] << ' ';
            for (int j = i + 1; j < K; ++j) {
                if (g[d[i]][d[j]]) {
                    ++cnt;
                }
            }
        }
//        cerr << '\n';
//        for (int i = 1; i <= N; ++i) {
//            for (int j = 1; j <= N; ++j) {
//                cerr << g[i][j];
//            }
//            cerr << '\n';
//        }
//        cerr << '\n';
        int delta = tot - cnt - cnt;
//        cerr << delta << '\n';
        if (delta >= 0) {
            op.push_back({});
            for (int i = 0; i < K; ++i) {
                op.back().push_back(d[i]);
            }
            for (int i = 0; i < K; ++i) {
                for (int j = 0; j < K; ++j) {
                    if (i == j) continue;
                    g[d[i]].flip(d[j]);
                }
            }
        } else if (urd(rng) < exp(delta / t2)) {
//            cerr << exp(-delta / t2) << '\n';
            op.push_back({});
            for (int i = 0; i < K; ++i) {
                op.back().push_back(d[i]);
            }
            for (int i = 0; i < K; ++i) {
                for (int j = 0; j < K; ++j) {
                    if (i == j) continue;
                    g[d[i]].flip(d[j]);
                }
            }
        }
    }
    int res = 0;
    for (int i = 1; i <= N; ++i) {
        for (int j = i + 1; j <= N; ++j) {
            res += g[i][j];
        }
    }
    return res;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    N = n, M = m, K = k, P = p;
    d.assign(n, 0);
    vector<vector<int>> ans;
    int mx = m;
    for (int i = 0; i < 100; ++i) {
        for (int j = 1; j <= n; ++j) {
            g[j] = 0;
        }
        for (int j = 0; j < m; ++j) {
            g[v[j]][u[j]] = g[u[j]][v[j]] = 1;
        }
        iota(d.begin(), d.end(), 1);
        int val = cooling();
        if (val > mx) {
            ans = op;
            mx = val;
        }
    }
    report(mx);
//    cerr << ans.size() << '\n';
    for (const auto &i : ans) {
        invert(i);
    }
}
