#include "perm.h"
#include <set>

int Case;

void init(int c, int t) {
    Case = c;
    return;
}

std::vector<int> perm(int n) {
    std::vector<int> pre(n, -1), suf(n, -1), a(n, -1);
    std::set<int> s;
    for (int i = 0; i < n; i++) {
        s.insert(i);
    }
    auto QueryPre = [&](int r) -> int {
        return ~pre[r] ? pre[r] : pre[r] = query(0, r);
    };
    int Position = 0;
    if (Case == 11 || Case == 12) {
        for (int i = n - 1; ~i; i--) {
            pre[i] = QueryPre(i);
            if (pre[i] == 0) {
                Position = i + 1;
                for (int j = 0; j < i; j++) {
                    pre[j] = 0;
                }
                break;
            }
        }
    } else {
        for (int i = 0, L, R, M; i < n; i++) {
            L = i, R = n - 1, M = L + R >> 1;
            for (; L < R; M = L + R >> 1) {
                QueryPre(M) != QueryPre(i) ? R = M : L = M + 1;
            }
            if (QueryPre(L) != QueryPre(i)) i = L;
            else break;
        }
        for (int i = 0; i < n; i++) {
            if (pre[i] == -1) pre[i] = pre[i - 1];
        }
    }
    auto QuerySuf = [&](int l) -> int {
        if (l && pre[l - 1]) suf[l] = 0;
        return ~suf[l] ? suf[l] : suf[l] = query(l, n - 1);
    };
    if (Case == 11 || Case == 12) {
        for (int i = 0; i <= Position; i++) {
            suf[i] = QuerySuf(i);
        }
        for (int i = Position + 1; i < n; i++) {
            suf[i] = 0;
        }
    } else {
        if (Case == 9 || Case == 10) {
            for (int i = 1; i < n; i++) {
                suf[i] = 0;
            }
            suf[0] = n;
        } else {
            for (int i = n - 1, L, R, M; ~i; i--) {
                L = 0, R = i, M = L + R + 1 >> 1;
                for (; L < R; M = L + R + 1 >> 1) {
                    QuerySuf(M) != QuerySuf(i) ? L = M : R = M - 1;
                }
                if (QuerySuf(L) != QuerySuf(i)) i = L;
                else break;
            }
            for (int i = n - 1; ~i; i--) {
                if (suf[i] == -1) suf[i] = suf[i + 1];
            }
        }
    }
    for (int i = 0; i < n - 1; i++) {
        if (pre[i] != pre[i + 1]) {
            a[i + 1] = pre[i];
            s.erase(pre[i]);
        }
    }
    for (int i = n - 1; i; i--) {
        if (suf[i] != suf[i - 1]) {
            a[i - 1] = suf[i];
            s.erase(suf[i]);
        }
    }
    for (int i = 0, j = 0; i < n; i++) {
        if (a[i] == -1) {
            int x = i == 0 ? -1e9 : pre[i - 1];
            int y = i == n - 1 ? -1e9 : suf[i + 1];
            auto it = s.lower_bound(std::max(x, y));
            a[i] = *it, s.erase(it);
        }
    }
    return a;
}
