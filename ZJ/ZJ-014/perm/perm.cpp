#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 30030;
void init(int c, int t) {
    return;
}
int id[N], pos[N];
std::vector<int> perm(int n) {
    vector<int> ans; ans.resize(n, 0);
    for (int i = 0; i < n; ++i) id[i] = pos[i] = 0;
    int l = 1, p0 = 0, lst = n, r = n - 2;
    while (l < n) {
        int x = query(l, n - 1);
        if (!x) break;
        if (x != lst) ans[l - 1] = x, id[x] = 1, pos[x] = l - 1;
        p0 = l, ++l, lst = x;
    }
    lst = n;
    while (r >= p0) {
        int x = query(0, r);
        if (x != lst) ans[r + 1] = x, id[x] = 2, pos[x] = r + 1;
        --r, lst = x;
    }
    l = r = p0;
    vector<int> rec;
    for (int i = 1; i < n; ++i) {
        if (id[i] == 1) {
            for (int j = l - 1; j > pos[i]; --j) rec.emplace_back(j);
            l = pos[i];
        }
        else if (id[i] == 2) {
            for (int j = r + 1; j < pos[i]; ++j) rec.emplace_back(j);
            r = pos[i];
        }
        else ans[rec.back()] = i, rec.pop_back();
    }
    return ans;
}
