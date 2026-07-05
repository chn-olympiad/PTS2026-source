#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
using namespace std;
void init(int c, int t) {}
struct tNode {
    int x, l, r;
    tNode() : x(0), l(0), r(0) {}
    tNode(int _x, int _l, int _r) : x(_x), l(_l), r(_r) {}
    friend bool operator <(tNode x, tNode y) { return x.x > y.x; }
};
vector<int> perm(int n) {
    int i, j, k, p = n - 1, lst;
    vector<int> a(n, 0), b(n, 0), res(n, 0);
    vector<bool> vis(n, false);
    for(i = 0; i < n - 1; i++) {
        a[i] = query(i + 1, n - 1);
        if(!a[i]) { p = i; break; }
    }
    for(i = n - 1; i > p; i--) {
        b[i] = query(0, i - 1);
    }
    for(i = 0; i < n; i++) if(!a[i] && !b[i]) { p = i; break; }
    vector<tNode> vec; res[p] = 0;
    for(i = p + 1, lst = p + 1; i < n; i++) if(i == n - 1 || b[i] != b[i + 1]) {
        if(lst < i) vec.emplace_back(b[i], lst, i - 1);
        res[i] = b[i], vis[b[i]] = true, lst = i + 1;
    }
    for(i = p - 1, lst = p - 1; i >= 0; i--) if(i == 0 || a[i] != a[i - 1]) {
        if(lst > i) vec.emplace_back(a[i], i + 1, lst);
        res[i] = a[i], vis[a[i]] = true, lst = i - 1;
    }
    int siz = vec.size(); sort(vec.begin(), vec.end()), vis[0] = true;
    if(!vec.empty()) for(i = n - 1, j = 0, k = vec[0].l; i >= 0; i--) if(!vis[i]) {
        res[k] = i, k++;
        if(k > vec[j].r && j < siz - 1) j++, k = vec[j].l;
    }
    return res;
}