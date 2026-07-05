#include "perm.h"

#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}

namespace USER1769027647 {
    using namespace std;
    int n;
    inline int L_bound(int l, int r, int x) {
        int L = 0, R = l + 1, mid;
        while (L < R) {
            mid = (L + R) >> 1;
            if (query(mid, r) > x) L = mid + 1;
            else R = mid;
        }
        return L - 1;
    }
    inline int R_bound(int l, int r, int x) {
        int L = r, R = n, mid;
        while (L < R) {
            mid = (L + R) >> 1;
            if (query(l, mid) > x) R = mid;
            else L = mid + 1;
        }
        return R;
    }
    inline vector<int> perm(int nn) {
        n = nn;
        vector<int> ans(n, 0);
        vector<int> epos;
        int l, r, x = 1; l = r = R_bound(0, 0, 0);
        while (l > 0 || r < n - 1) {
            int nps, y;
            if (query(0, r) > x) {
                nps = L_bound(l, r, x);
                for (int i = nps + 1; i < l; ++i)
                    epos.emplace_back(i);
                l = nps;
            } else {
                nps = R_bound(l, r, x);
                for (int i = r + 1; i < nps; ++i)
                    epos.emplace_back(i);
                r = nps;
            }
            y = query(l, r);
            ans[nps] = x;
            for (int i = x + 1; i < y; ++i) {
                ans[epos.back()] = i;
                epos.pop_back();
            }
            x = y;
        }
        // for (int i = 0; i < n; ++i) printf("%d ", ans[i]); puts("");
        return ans;
    }
}

std::vector<int> perm(int n) {
    return USER1769027647::perm(n);
}
