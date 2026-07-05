#include "perm.h"

void init(int c, int t) {
    return ;
}

std::vector<int> perm(int n) {
    int x = query(1, n - 1), y = query(0, n - 2);
    int p1 = 0, p2 = n - 1;
    std::vector<int> ans(n, -1);
    std::vector<bool> f(n);
    ans[0] = x, ans[n - 1] = y, f[x] = f[y] = 1;
    int k = n - 1;
    while (p1 + 1 < p2) {
        int tx = x, ty = y;
        if (x > y) p1++, x = query(p1 + 1, p2);
        else p2--, y = query(p1, p2 - 1);
        if (tx != x) ans[p1] = x, f[x] = 1;
        if (ty != y) ans[p2] = y, f[y] = 1;
    }
    for (int l = 0, r = n - 1, k = n - 1; l < r; ) {
        if (ans[l] > ans[r]) {
            l++;
            while (l < r && ans[l] == -1) {
                while (k && f[k]) k--;
                f[k] = 1, ans[l] = k, l++;
            }
        } else {
            r--;
            while (l < r && ans[r] == -1) {
                while (k && f[k]) k--;
                f[k] = 1, ans[r] = k, r--;
            }
        }
    }
    return ans;
}