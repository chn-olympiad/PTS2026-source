#include "starmap.h"
#include <bitset>
using namespace std;

const int N(505);
int kase, tid;
vector<int> G[N];
bitset<N> able[N];

void init(int c, int t) {
    kase = c, tid = t;
    return;
}

namespace K2 {
    void solve(int n) {
        report(n * (n - 1) / 2);
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (!able[i][j]) {
                    able[i][j] = able[j][i] = 1;
                    invert({i, j});
                }
            }
        }
    }
}
namespace K3 {
    void solve(int n) {
        vector<vector<int> > opts;
        while (1) {
            bool f = 0;
            for (int i = 1; i <= n; i++) {
                if (able[i].count() < n - 2) {
                    int j = 1, k;
                    while (j == i || able[i][j]) j++;
                    k = j + 1;
                    while (k == i || able[i][k]) k++;
                    able[i].flip(j), able[j].flip(i);
                    able[i].flip(k), able[k].flip(i);
                    able[j].flip(k), able[k].flip(j);
                    opts.push_back({i, j, k});
                    f = 1;
                    break;
                }
            }
            if (!f) break;
        }
        int ans = 0;
        for (int i = 1; i <= n; i++) ans += able[i].count();
        report(ans / 2);
        for (auto &v : opts) invert(v);
    }
}
namespace C1 {
    bitset<N> opt; int tot;
    static inline bool dfs(int p, int lst, int nn) {
        if (!lst) {
            if (nn - tot > tot) return 1;
        }
        for (int i = p; i; i--) {
            tot += (opt & able[i]).count();
            opt.flip(i);
            if (dfs(i - 1, lst - 1, nn)) return 1;
            opt.flip(i);
            tot -= (opt & able[i]).count();
        }
        return 0;
    }
    void solve(int n, int k) {
        vector<bitset<N> > opts;
        while (opt = tot = 0, dfs(n, k, k*(k-1)/2)) {
            opts.emplace_back(opt);
            for (int i = 1; i <= n; i++) {
                if (!opt[i]) continue;
                for (int j = i + 1; j <= n; j++) {
                    if (!opt[j]) continue;
                    able[i].flip(j), able[j].flip(i);
                }
            }
        }
        int ans = 0;
        for (int i = 1; i <= n; i++) ans += able[i].count();
        report(ans / 2);
        for (auto &v : opts) {
            vector<int> OP(0);
            for (int i = 1; i <= n; i++) if (v[i]) OP.push_back(i);
            invert(OP);
        }
    }
}
void starmap(int n, int m, int k, int p, vector<int> u,
    vector<int> v) {
    for (int i = 1; i <= n; i++) G[i].clear(), able[i] = 0;
    for (int i = 0; i < m; i++) {
        G[u[i]].emplace_back(v[i]);
        G[v[i]].emplace_back(u[i]);
        able[u[i]][v[i]] = able[v[i]][u[i]] = 1;
    }
    if (k == 2) return K2::solve(n);
    if (k == 3) return K3::solve(n);
    if (n <= 18) return C1::solve(n, k);
}
