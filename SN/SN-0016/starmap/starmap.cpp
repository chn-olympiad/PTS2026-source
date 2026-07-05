#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 505;
int C;
void init(int c, int t) {
    C = c;
    return;
}
set<int>st[N];
void starmap(int n, int m, int k, int P, vector<int>u, vector<int>v) {
    if (5 <= C && C <= 7) {
        for (int i = 1; i <= n; i++) st[i].clear();
        for (int i = 1; i <= n; i++)
                for (int j = 1; j <= n; j++)
                    if (i != j) st[i].insert(j);
        for (int i = 0; i < m; i++) st[u[i]].erase(v[i]), st[v[i]].erase(u[i]);
        vector<vector<int>>va;
        while (1) {
            int p = 0, sm = 0;
            for (int i = 1; i <= n; i++) {
                sm += st[i].size();
                if (st[i].size() > 1) p = i;
            }
            if (!p) {
                sm = n * (n - 1) / 2 - (sm / 2);
                report(sm);
                for (auto i : va) invert(i);
                return;
            }
            int x = *st[p].begin(), y = *(--st[p].end());
            st[p].erase(x), st[x].erase(p);
            st[p].erase(y), st[y].erase(p);
            if (st[x].find(y) != st[x].end()) st[x].erase(y), st[y].erase(x);
            else st[x].insert(y), st[y].insert(x);
            va.push_back({x, y, p});
        }
    }
}
