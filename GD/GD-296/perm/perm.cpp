#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define rep(i, s, t) for (int i = s; i <= t; i++)
#define pre(i, s, t) for (int i = s; i >= t; i--)
void init(int c, int t) {}
vector<int> perm(int n) {
    vector<int> ans(n, -1), fa(n);
    iota(begin(fa), end(fa), 0);
    int bl, br, l = 0, r = n - 1;
    function<int(int)> find = [&](int x) {
        return x == fa[x] ? x : (x = find(fa[x]));
    };
    while (l <= r) {
        int mid = (l + r) / 2;
        if (query(l, mid) > 0) r = mid - 1;
        else l = mid + 1;
    }
    ans[r + 1] = 0, bl = br = r + 1, fa[bl] = bl + 1;
    rep(i, 1, n - 1) {
        if (query(bl, br) > i) {
            l = find(bl);
            ans[l] = i, fa[l] = l + 1;
            continue;
        }
        l = 0, r = bl - 1;
        bool fg = 0;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (query(mid, br) > i) l = mid + 1, fg = 1;
            else r = mid - 1;
        } l--;
        if (fg || (l != -1 && ans[l] == -1 && query(l, br) > i)) {
            ans[l] = i, bl = l, fa[bl] = bl + 1;
            continue;
        }
        l = br + 1, r = n - 1, fg = 0;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (query(bl, mid) > i) r = mid - 1, fg = 1;
            else l = mid + 1;
        } r++;
        if (fg || (r != n - 1 && ans[r] == -1 && query(bl, l) > i)) {
            ans[l] = i, br = l, fa[br] = br + 1;
            continue;
        }
    }
    return ans;
}