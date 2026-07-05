#include "perm.h"
#include <bits/stdc++.h>
using std::vector;
const int N = 3e4 + 10;
int a[N], tot, vis[N], s[N], ts;
struct Node {
    int l, r, x;
    bool operator < (const Node &rhs) const { return x > rhs.x; }
}stk[N];
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    for (int i = 0; i < n; i++) vis[i] = 0;
    vector <int> ans;
    ans.resize (n);
    int id = 0;
    tot = 0;
    for (int i = 0, las = 0; i < n; i++) {
        if (i + 1 < n) a[i] = query (i + 1, n - 1);
        else a[i] = 0;
        if (i == 0 || a[i] != a[i - 1]) {
            ans[i] = a[i], vis[a[i]] = 1;
            // fpr ("i = %d  a = %d\n", i, a[i]);
            if (las + 1 <= i - 1) stk[++tot] = (Node) {las + 1, i - 1, a[las]};
            las = i;
        }
        if (a[i] == 0) {
            id = i;
            break;
        }
    }

    // for (int i = 0; i < n; i++) fpr ("%d ", a[i]);
    // fpr ("\n");

    a[id] = 0;
    for (int i = n - 1, las = n; i >= id; i--) {
        if (i != id) a[i] = query (0, i - 1);
        if (i == n - 1 || a[i] != a[i + 1]) {
            ans[i] = a[i], vis[a[i]] = 1;
            // fpr ("a = %d\n", a[i]);
            if (i + 1 <= las - 1) stk[++tot] = (Node) {i + 1, las - 1, a[las]};
            las = i;
        }
    }

    ts = 0;
    for (int i = 0; i < n; i++)
        if (!vis[i]) s[++ts] = i;
    
    // for (int i = 0; i < n; i++) fpr ("%d ", vis[i]);
    // fpr ("\n");

    std::sort (stk + 1, stk + tot + 1);
    for (int i = 1; i <= tot; i++)
        for (int j = stk[i].l; j <= stk[i].r; j++)
            ans[j] = s[ts--];
    // for (int i = 0; i < n; i++) fpr ("%d ", ans[i]);
    // fpr ("\n");
    return ans;
}