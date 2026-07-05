#include "starmap.h"
#include <bits/stdc++.h>

namespace Solver {

constexpr int N = 505;
std::set<int> g[N];
int TestId;

namespace BF1 {
    inline void work(int n) {
        std::vector<std::set<int>> disconnected(n+1);
        std::vector<std::vector<int>> ops;
        for (int i = 1; i <= n; i++)
            for (int j = i+1; j <= n; j++)
                if (!g[i].count(j))
                    disconnected[i].insert(j),
                    disconnected[j].insert(i);
        while (true) {
            bool flg = false;
            for (int i = 1; i <= n; i++)
                if (disconnected[i].size() >= 2) {
                    flg = true;
                    int u = *disconnected[i].begin(), v = *std::next(disconnected[i].begin());
                    if (disconnected[u].count(v)) {
                        disconnected[u].erase(v);
                        disconnected[v].erase(u);
                    } else {
                        disconnected[u].insert(v);
                        disconnected[v].insert(u);
                    }
                    disconnected[u].erase(i);
                    disconnected[v].erase(i);
                    disconnected[i].erase(disconnected[i].begin());
                    disconnected[i].erase(disconnected[i].begin());
                    ops.push_back({i, u, v});
                    break;
                }
            if (!flg) break;
        }
        int cnt = 0;
        for (int i = 1; i <= n; i++)
            cnt += disconnected[i].size();
        report(n * (n-1) / 2 - cnt / 2);
        for (const auto &op : ops) invert(op);
    }
}

inline void work(int n, int m, int k, const int invertLimit, const std::vector<int> &u, const std::vector<int> &v) {
    for (int i = 1; i <= n; i++) std::set<int>().swap(g[i]);
    for (int i = 0; i < m; i++) g[u[i]].insert(v[i]), g[v[i]].insert(u[i]);
    switch (TestId) {
    case 5: case 6: case 7: BF1::work(n); break;
    }
}

}

void init(int c, int ) { Solver::TestId = c; }
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    Solver::work(n, m, k, p, u, v);
}