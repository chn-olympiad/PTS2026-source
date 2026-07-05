#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {}
vector<pair<int, int>> v1, v2;
int del[300005];
vector<int> perm(int n) {
    for (int i = 0; i < n; i++) del[i] = 0;
    v1.clear(), v2.clear();
    int p = 1, now = n + 1;
    while (1) {
        int x = query(p, n - 1);
        if (x < now) v1.push_back({p - 1, x}), del[x] = 1, now = x;
        if (x == 0) break;
        ++p;
    }
    now = n + 1;
    for (int i = n - 2; i >= p - 1; i--) {
        int x = query(0, i);
        if (x < now) v2.push_back({i + 1, x}), del[x] = 1, now = x;
    }
    v2.push_back({p - 1, 0});
    vector<int> ans(n, 0);
    int i = 0, j = 0, t = n - 1;
    while (i < v1.size() - 1 || j < v2.size() - 1) {
        if (i < v1.size() - 1 && (j == v2.size() - 1 || v1[i].second > v2[j].second)) {
            ans[v1[i].first] = v1[i].second;
            for (int k = v1[i].first + 1; k < v1[i + 1].first; k++) {
                while (del[t]) --t;
                ans[k] = t, del[t] = 1;
            }
            ++i;
        } else {
            ans[v2[j].first] = v2[j].second;
            for (int k = v2[j].first - 1; k > v2[j + 1].first; k--) {
                while (del[t]) --t;
                ans[k] = t, del[t] = 1;
            }
            ++j;
        }
    }
    return ans;
}