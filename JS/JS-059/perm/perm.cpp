#include "perm.h"

int C;
void init(int c, int t) {
    C = c;
    return;
}
int fa[30005];

int fd(int x) {
    if (x == fa[x]) return x;
    return fa[x] = fd(fa[x]);
}

std::vector<int> perm(int n) {
    std::vector<int> a(n);

    for (int i = 0; i < n; i++) a[i] = -1, fa[i] = i;
    int mx = 1, l = 0, r = n - 1;
    while (l < r) {
        int mid = l + r >> 1;
        int q = query(l, mid);
        if (q > 0) r = mid;
        else l = mid + 1;
    }
    a[l] = 0;
    if (C == 11 || C == 12) {
        int q;
        while (l > 0 && r < n - 1) {
            q = query(l - 1, r);
            if (q == mx) a[++r] = mx++;
            else a[--l] = mx++;
        }
        if (r < n - 1) {
            for (int i = r + 1; i < n; i++) a[i] = i;
        }
        if (l > 0) {
            for (int i = l - 1; i >= 0; i--, mx++) a[i] = mx;
        }
        return a;
    }
    while (mx < n) {
        bool fnd = 0;
        int q1 = query(0, r);
        if (q1 > mx) {
            for (int i = l - 1; i > 0; i--) {
                int q = query(i, r);
                if (q > mx) {
                    a[i] = mx;
                    int c = mx + 1;
                    for (int j = fd(i + 1); j < r && c < q; j = fd(j + 1)) {
                        if (a[j] < 0) a[j] = c, c++, fa[j] = fd(j + 1);
                    }
                    mx = q, l = i, fnd = 1;
                    break;
                }
            }
            if (!fnd) {
                a[0] = mx;
                int c = mx + 1;
                for (int j = fd(1); j < r && c < q1; j = fd(j + 1)) {
                    if (a[j] < 0) a[j] = c, c++, fa[j]  = fd(j + 1);
                }
                mx = q1, l = 0;
            }
        } else {
            for (int i = r + 1; i < n; i++) {
                int q = query(l, i);
                if (q > mx) {
                    a[i] = mx;
                    int c = mx + 1;
                    for (int j = fd(l + 1); j < i && c < q; j = fd(j + 1)) {
                        if (a[j] < 0) a[j] = c, c++, fa[j]  = fd(j + 1);
                    }
                    mx = q, r = i;
                    break;
                }
            }
        }
    }
    return a;
}
