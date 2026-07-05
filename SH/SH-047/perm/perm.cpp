#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return ;
}
bool cmp(pair<int, int> A, pair<int, int> B) {
    return A.second > B.second;
}
std::vector<int> perm(int n) {
    vector<int> a(n, 0), ans(n, 0), us(n, 0);
    us[0] = 1;
    int res = 0;
    vector<pair<int, int> > q;
    a[0] = a[n - 1] = n;
    for (int i = n - 2; i >= 0; --i) {
        a[i] = query(0, i);
        if (a[i] == 0) {
            res = i + 1;
            break;
        }
    }
    for (int i = res - 1; i > 0; --i)
        a[i] = query(i, n - 1);
    for (int i = res + 1; i < n; ++i) {
        if (a[i] == a[i - 1]) q.push_back({i, a[i] + 1});
        else ans[i] = a[i - 1], us[a[i - 1]] = 1;
    }
    a[res] = query(res, n - 1);
    for (int i = res - 1; ~i; --i) {
        if (a[i] == a[i + 1]) q.push_back({i, a[i] + 1});
        else ans[i] = a[i + 1], us[a[i + 1]] = 1;
    }
    sort(q.begin(), q.end(), cmp);
    for (int id = 0, i = n - 1; ~i; --i) {
        if (us[i]) continue;
        ans[q[id].first] = i; ++id;
    }
    return ans;
}