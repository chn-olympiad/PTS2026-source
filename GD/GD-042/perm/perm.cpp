// 记得再拼几档
// 不用拼了，过了
#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
vector<int> cache;
int qry(int l, int r) {
    if (l == 0) {
        if (cache[r] != -1) return cache[r];
        return cache[r] = query(l, r);
    }
    return query(l, r);
}
vector<int> perm(int n) {
    vector<int> ans(n, -1);
    cache = vector<int>(n, -1);
    cache[n - 1] = n;
    int pos = 0;
    for (int i = n - 1; i >= 0; i--) {
        if (qry(0, i) == 0) {
            pos = i + 1;
            break;
        }
    }
    ans[pos] = 0;
    int val = qry(0, pos);
    vector<pair<int, int>> vec;
    for (int i = pos + 1; i < n; i++) {
        int res = qry(0, i);
        if (res != val) {
            ans[i] = val;
            val = res;
        }
        if (ans[i] == -1) vec.emplace_back(val, i);
    }
    val = qry(pos, n - 1);
    for (int i = pos - 1; i >= 0; i--) {
        int res = qry(i, n - 1);
        if (res != val) {
            ans[i] = val;
            val = res;
        }
        if (ans[i] == -1) vec.emplace_back(val, i);
    }
    vector<int> vis(n, 0);
    for (int i = 0; i < n; i++) if (ans[i] != -1) vis[ans[i]] = 1;
    sort(vec.begin(), vec.end());
    for (int i = 0, j = 0; i < vec.size(); i++) {
        while (vis[j]) j++;
        vis[j] = 1;
        ans[vec[i].second] = j;
    }
    // for (int i = 0; i < n; i++) cerr << ans[i] << " ";
    // cerr << "\n";
    return ans;
}
