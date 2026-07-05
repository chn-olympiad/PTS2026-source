#include "perm.h"
#include <bits/stdc++.h>

namespace Solver {

int TestId;
using Map = std::map<std::pair<int,int>, int>;
Map queryMap;
inline int query(int l, int r) {
    if (!queryMap.count({l, r})) {
        int res = ::query(l, r);
        queryMap[{l, r}] = res;
        return res;
    }
    return queryMap[{l, r}];
}
inline std::vector<int> work(int n) {
    Map().swap(queryMap);
    queryMap[{0, n-1}] = n;
    std::vector<int> p(n);
    int zeroPos = 0;
    if (TestId != 9 && TestId != 10) {
        int l = 0, r = n-1, mid;
        while (l < r) {
            mid = l + r >> 1;
            if (query(l, mid)) r = mid;
            else l = mid + 1;
        }
        zeroPos = l;
    }
    p[zeroPos] = 0;
    int l = zeroPos, r = zeroPos;
    std::stack<int> unsetted;
    for (int cur = 1; cur < n; ) {
        if (query(l, n-1) > cur) { // cur on right
            int nr = r;
            if (TestId != 13 && TestId != 14)
                while (nr < n && query(l, nr+1) <= cur) ++nr;
            else
                for (int k = 15; k >= 0; k--) {
                    int qr = nr + (1 << k);
                    if (qr < n && query(l, qr) <= cur) nr = qr;
                } // query(l, nr+1) > cur
            p[nr+1] = cur;
            for (int i = nr; i > r; i--) unsetted.push(i);
            r = nr+1;
        } else { // cur on left
            int nl = l;
            if (TestId != 13 && TestId != 14)
                while (nl >= 0 && query(nl-1, r) <= cur) --nl;
            else
                for (int k = 15; k >= 0; k--) {
                    int ql = nl - (1 << k);
                    if (ql >= 0 && query(ql, r) <= cur) nl = ql;
                } // query(nl-1, r) > cur
            p[nl-1] = cur;
            for (int i = nl; i < l; i++) unsetted.push(i);
            l = nl-1;
        }
        int now = query(l, r);
        assert(unsetted.size() >= now - cur - 1);
        for (int x = cur+1; x < now; x++) {
            int pos = unsetted.top(); unsetted.pop();
            p[pos] = x;
        }
        cur = now;
    }
    return p;
}

}

void init(int c, int ) { Solver::TestId = c; }
std::vector<int> perm(int n) { return Solver::work(n); }