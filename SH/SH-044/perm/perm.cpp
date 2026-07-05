#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t) {}

inline void chkmax(int &x, int y) {
    if (x < y) x = y;
}

inline void chkmin(int &x, int y) {
    if (x > y) x = y;
}

std::vector<int> perm(int n) {
    std::vector<int> q(n), p(n);
    std::vector<int> L(n), R(n, n);
    std::vector<int> pre(n), suf(n);

    int pos = 1;
    suf[0] = pre.back() = n;
    for (; pos < n; pos++) {
        suf[pos] = query(pos, n - 1);
        if (suf[pos] == 0) break;
    }
    for (int i = n - 2; i >= pos - 1; i--) {
        pre[i] = query(0, i);
    }

    for (int i = 0; i < n; i++) {
        if (pre[i]) chkmin(R[pre[i] - 1], i);
        if (suf[i]) chkmax(L[suf[i] - 1], i);
    }
    for (int i = n - 1; i >= 1; i--) {
        chkmin(R[i - 1], R[i]);
        chkmax(L[i - 1], L[i]);
    }

    for (int i = 0; i < n; i++) {
        if (pre[i] < n) chkmax(L[pre[i]], i + 1);
        if (suf[i] < n) chkmin(R[suf[i]], i - 1);
    }
    
    std::iota(p.begin(), p.end(), 0);
    std::sort(p.begin(), p.end(), [&](int i, int j) {
        if (R[i] - L[i] != R[j] - L[j]) {
            return R[i] - L[i] < R[j] - L[j];
        } else {
            return L[i] < L[j];
        }
    });
    
    std::multiset<int> P(p.begin(), p.end());
    for (auto &x : p) {
        auto it = P.lower_bound(L[x]);
        // assert(it != P.end() && *it <= R[x]);
        q[*it] = x, P.erase(it);
    }
    return q;
}
