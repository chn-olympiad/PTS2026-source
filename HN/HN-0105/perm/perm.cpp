#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int tid;
void init(int c, int t) {
    tid = c;
    return;
}
int a[30005], fa[30005];
int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
vector<int> perm(int n) {
    vector<int> ans;
    for (int i = 0; i <= n; i++)
        fa[i] = i, a[i] = 0;
    int l = 0, r = n - 1, now = n, tmpl = -1, tmpr = -1;
    while (l < r) {
        int lv, rv;
        if (tmpl > -1)
            lv = tmpl;
        else
            lv = query(l, r - 1);
        if (tmpr > -1)
            rv = tmpr;
        else
            rv = query(l + 1, r);
        if (lv < rv) {
            a[l] = find(rv);
            fa[a[l]] = find(a[l] + 1);
            tmpl = lv, tmpr = -1;
            now = rv, l++;
        }
        else {
            a[r] = find(lv);
            fa[a[r]] = find(a[r] + 1);
            tmpl = -1, tmpr = rv;
            now = lv, r--;
        }
    }
    for (int i = 0; i < n; i++)
        ans.push_back(a[i]);
    return ans;
}