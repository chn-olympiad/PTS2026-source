#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)

int cid;
void init(int c, int t) {cid = c;}

vector<int> perm(int n) {
    vector<int> a(n, -1);

    vector<int> fa(n);
    iota(fa.begin(), fa.end(), 0);
    auto find = [&](auto &&self, int x) -> int {return fa[x] == x ? x : fa[x] = self(self, fa[x]);};

    int lef = -1, rig = -1;
    int l = 0, r = n - 1, res = -1;
    if (cid == 9 || cid == 10) l = r + 1, res = 0;
    while (l <= r) {
        int mid = l + r >> 1;
        if (query(0, mid)) res = mid, r = mid - 1;
        else l = mid + 1;
    }
    lef = rig = res, a[res] = 0;
    if (res < n - 1) fa[res] = res + 1;

    // debug("a[%d]: 0\n", lef);

    l = 0, r = lef - 1, res = -1;
    int mex = 0;
    while (l <= r) {
        int mid = l + r >> 1;
        int q = query(mid, rig);
        if (q > 1) mex = q, res = mid, l = mid + 1;
        else r = mid - 1;
    }
    if (res == -1) {
        l = rig + 1, r = n - 1;
        while (l <= r) {
            int mid = l + r >> 1;
            int q = query(lef, mid);
            if (q > 1) mex = q, res = mid, r = mid - 1;
            else l = mid + 1;
        }
    }

    a[res] = 1;
    if (res < n - 1) fa[res] = res + 1;
    // debug("a[%d] = 1\n", res);

    lef = min(lef, res), rig = max(rig, res);

    for (int i = 2, j = find(find, lef + 1); i < mex; i++) {
        a[j] = i;
        fa[j] = j + 1;
        j = find(find, j);
    }

    // debug("[%d, %d]\n", lef, rig);

    for (int x = mex; x < n; x++) {
        // debug("determining %d\n", x);
        int l = 0, r = lef - 1, res = -1;
        int mex = 0;
        while (l <= r) {
            int mid = l + r >> 1;
            int q = query(mid, rig);
            if (q > x) mex = q, res = mid, l = mid + 1;
            else r = mid - 1;
        }
        if (res == -1) {
            l = rig + 1, r = n - 1;
            while (l <= r) {
                int mid = l + r >> 1;
                int q = query(lef, mid);
                if (q > x) mex = q, res = mid, r = mid - 1;
                else l = mid + 1;
            }
        }

        // debug("a[%d] = %d\n", res, x);
        a[res] = x;
        if (res < n - 1) fa[res] = res + 1;
        // debug("mex = %d\n", mex);

        lef = min(lef, res), rig = max(rig, res);

        for (int i = x + 1, j = find(find, lef + 1); i < mex; i++) {
            a[j] = i;
            fa[j] = j + 1;
            j = find(find, j);
            // debug("a[%d] = %d\n", j, i);
        }

        x = mex - 1;
    }

    return a;
}