

#include "starmap.h"
#include <map>
#include <cstdio>
#include <algorithm>

using namespace std;

namespace {
    int C;
    bool on[509][509];
    vector<int> o;
    map<vector<int>, bool> mp;
    bool cs[509];
    int cc[509];
}
void init (int c, int t) {C = c; return;}
void starmap (int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    for (int i = 1; i <= n; i++) {
        cc[i] = n - 1;
        for (int j = 1; j <= n; j++) on[i][j] = 0;
    }
    for (int i = 0; i < m; i++) {
        if (u[i] > v[i]) swap(u[i], v[i]);
        on[u[i]][v[i]] = on[v[i]][u[i]] = 1;
        cc[u[i]]--, cc[v[i]]--;
    }
    if (k == 2) {
        report(n * (n - 1) / 2);
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                if (!on[i][j]) invert({i, j});
    }
    else {
        mp.clear();
        while (true) {
            int mx = 0, t, c;
            for (int i = 1; i <= n; i++)
                if (cc[i] > mx) mx = cc[i], t = i;
            if (!mx) break;
            o.clear(), o.push_back(t), cs[t] = true;
            int dt = 0;
            for (int i = 1; i < k; i++) {
                mx = -1e9;
                for (int j = 1; j <= n; j++) {
                    if (!cs[j]) {
                        c = 0;
                        for (int v : o)
                            if (!on[v][j]) c++;
                            else c--;
                        if (c > mx) mx = c, t = j;
                    }
                }
                dt += mx, o.push_back(t), cs[t] = true;
            }
            if (dt < 0) break;
            sort(o.begin(), o.end());
            mp[o] ^= 1;
            for (int v : o) cs[v] = false;
            for (int v1 : o)
                for (int v2 : o)
                    if (v1 != v2) {
                        if (v1 < v2) {
                            if (on[v1][v2]) cc[v1]++, cc[v2]++;
                            else cc[v1]--, cc[v2]--;
                        }
                        on[v1][v2] ^= 1;
                    }
        }
        int ans = 0;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++) ans += on[i][j];
        report(ans);
        for (auto v : mp)
            if (v.second) invert(v.first);
    }
}