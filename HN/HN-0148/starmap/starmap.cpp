#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

const int N = 505;

int n, m, k, p, a[N];
bool e[N][N];
vector<vector<int>> b[N][N];

void init(int c, int t) {

}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    fill(e[1] + 1, e[n] + n + 1, false);
    for (int i = 0; i < m; i++) {
        e[u[i]][v[i]] = e[v[i]][u[i]] = true;
    }

    auto dfs = [n, k](auto&& self, int i, int lst) -> void {
        if (i > k) {
            b[n][k].emplace_back(a + 1, a + k + 1);
            return ;
        }
        for (int j = lst + 1; j <= n; j++) {
            a[i] = j;
            self(self, i + 1, j);
        }
    };

    if (b[n][k].empty()) {
        dfs(dfs, 1, 0);
    }

    unordered_set<int> opt;
    bool flag = true;
    int c = m;
    
    while (flag && p) {
        flag = false;
        for (int i = 0; i < b[n][k].size(); i++) {
            if (opt.count(i)) {
                continue;
            }
            const vector<int>& v = b[n][k][i];
            int d = 0;
            for (int x = 0; x < k; x++) {
                for (int y = x + 1; y < k; y++) {
                    d += e[v[x]][v[y]] ? -1 : 1;
                }
            }
            if (d > 0) {
                c += d;
                opt.insert(i);
                flag = true;
                for (int x = 0; x < k; x++) {
                    for (int y = x + 1; y < k; y++) {
                        e[v[x]][v[y]] ^= 1;
                        e[v[y]][v[x]] ^= 1;
                    }
                }
                if (--p == 0) {
                    break;
                }
            }
        }
    }

    report(c);
    for (int i : opt) {
        // cout << "invert ";
        // for (int j = 1; j <= k; j++) {
        //     cout << b[i][j] << ' ';
        // }
        // cout << '\n';
        invert(b[n][k][i]);
    }
}