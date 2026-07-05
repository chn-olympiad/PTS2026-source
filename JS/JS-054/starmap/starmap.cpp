#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    ;
}
const int M = 505;
bool to[M][M];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    memset(to, 0, sizeof(to));
    for (int i = 0; i < m; i++) to[u[i]][v[i]] = 1;
    vector<vector<int>> ans;
    for (int i = 1; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (!to[i][j]) {
                to[i][j] = 1, to[i][n] ^= 1, to[j][n] ^= 1;
                vector<int> a;
                a.push_back(i), a.push_back(j), a.push_back(n);
                ans.push_back(a);
            }
        }
    }
    vector<int> lst;
    for (int i = 1; i < n; i++) {
        if (!to[i][n]) lst.push_back(i);
    }
    int cur = n * (n - 1) / 2 - lst.size();
    for (int i = 0; i < lst.size(); i += 2) {
        vector<int> a;
        a.push_back(lst[i]);
        a.push_back(lst[i + 1]);
        a.push_back(n);
        ans.push_back(a);
        cur++;
    }
    report(cur);
    for (auto v : ans) invert(v);
}