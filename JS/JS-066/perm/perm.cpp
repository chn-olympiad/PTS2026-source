//[10:34] 读错题了，写了2h 0pts做法/ll
#include "perm.h"
#include <set>

void init(int c, int t) {
    return;
}
int getp0(int n) {
    int l = 0, r = n - 1;
    while (l < r) {
        int mid = l + r >> 1;
        if (query(0, mid) == 0) l = mid + 1;
        else r = mid;
    }
    return l;
}
std::vector<int> perm(int n) {
    std::vector<int> ans(n, 0);
    std::vector<int> qzh(n, 0);
    std::vector<int> hzh(n, 0);
    int p0 = 1;
    hzh[0] = qzh[n-1] = n;
    while (1) {
        if (p0 == n) break;
        hzh[p0] = query(p0, n-1);
        if (hzh[p0] == 0) {
            break;
        }
        p0++;
    }
    p0--;
    qzh[p0] = query(0, p0);
    for (int i = p0 + 1; i < n-1; i++) qzh[i] = query(0, i);
    std::set<int> st; st.clear();
    for (int i = 0; i < n; i++) st.insert(i);
    int l = p0, r = p0, val = 1;
    auto Mdfv = [&](int p, int v) {
        ans[p] = v;
        st.erase(p);
    };
    Mdfv(p0, 0);
    while (val != n) {
        int ll = l, rr = r;
        if (hzh[ll] < qzh[rr]) {
            while (ll--, hzh[ll] == hzh[l]);
            Mdfv(ll, val++);
        } else {
            while (rr++, qzh[rr] == qzh[r]);
            Mdfv(rr, val++);
        }
        while (val < hzh[ll] && val < qzh[rr]) {
            auto it = st.lower_bound(ll);
            Mdfv(*it, val++);
        }
        l = ll, r = rr;
    }
    return ans;
}
