#include <bits/stdc++.h>
#include "perm.h"

int C, T;

void init(int c, int t) {
    C = c, T = t;
}

std::vector<int> perm(int n) {
    int l, r, val = 1, c = 0;
    std::set<int> st;
    std::vector<int> ans(n), qry(n);
    if (C == 9 || C == 10) {
        l = 0, r = 0;
        while (r + 1 < n) {
            int res = query(l, ++r);
            if (res > val) {
                ans[r] = ++c;
                for (int i = 0; i < res - val - 1; i++) {
                    auto it = st.lower_bound(l);
                    ans[*it] = ++c;
                    st.erase(it);
                }
                val = res;
            } else {
                st.insert(r);
            }
        }
        return ans;
    }
    if (C == 11 || C == 12) {
        for (int i = 0; i < n; i++) qry[i] = query(i, n - 1);
        for (int i = 0; i < n; i++) if (qry[i]) l = i;
        r = l;
        while (l || r + 1 < n) {
            bool op = false;
            if (l && r + 1 < n) {
                if (qry[l] > val) op = true;
            } else if (r + 1 < n) {
                op = true;
            }
            if (op) {
                ans[++r] = ++c;
            } else {
                ans[--l] = ++c;
            }
            val++;
        }
        return ans;
    }
    l = 0, r = n - 1;
    while (l + 1 < r) {
        int mid = l + r >> 1;
        if (query(0, mid)) r = mid;
        else l = mid;
    }
    l = r;
    if (C == 13 || C == 14) {
        for (int i = 0; i < n; i++) if (i != l) st.insert(i);
        while (l || r + 1 < n) {
            bool op = false;
            if (l && r + 1 < n) {
                if (query(l, n - 1) > val) op = true;
            } else if (r + 1 < n) {
                op = true;
            }
            if (op) {
                int L = r, R = n - 1;
                while (L + 1 < R) {
                    int mid = L + R >> 1;
                    if (query(l, mid) > val) R = mid;
                    else L = mid;
                }
                r = R;
                st.erase(r);
                ans[r] = ++c;
                int res = query(l, r);
                for (int i = 0; i < res - val - 1; i++) {
                    auto it = st.lower_bound(l);
                    ans[*it] = ++c;
                    st.erase(it);
                }
                val = res;
            } else {
                int L = 0, R = l;
                while (L + 1 < R) {
                    int mid = L + R >> 1;
                    if (query(mid, r) > val) L = mid;
                    else R = mid;
                }
                l = L;
                st.erase(l);
                ans[l] = ++c;
                int res = query(l, r);
                for (int i = 0; i < res - val - 1; i++) {
                    auto it = st.lower_bound(l);
                    ans[*it] = ++c;
                    st.erase(it);
                }
                val = res;
            }
        }
        return ans;
    }
    while (l || r + 1 < n) {
        bool op = false;
        if (l && r + 1 < n) {
            if (query(l, n - 1) > val) op = true;
        } else if (r + 1 < n) {
            op = true;
        }
        if (op) {
            while (true) {
                int res = query(l, ++r);
                if (res > val) {
                    ans[r] = ++c;
                    for (int i = 0; i < res - val - 1; i++) {
                        auto it = st.lower_bound(l);
                        ans[*it] = ++c;
                        st.erase(it);
                    }
                    val = res;
                    break;
                } else {
                    st.insert(r);
                }
            }
        } else {
            while (true) {
                int res = query(--l, r);
                if (res > val) {
                    ans[l] = ++c;
                    for (int i = 0; i < res - val - 1; i++) {
                        auto it = st.lower_bound(l);
                        ans[*it] = ++c;
                        st.erase(it);
                    }
                    val = res;
                    break;
                } else {
                    st.insert(l);
                }
            }
        }
    }
    return ans;
}