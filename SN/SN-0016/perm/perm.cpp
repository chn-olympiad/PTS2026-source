#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 5;

int pre[N], suf[N];
void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
    memset(pre, 0, sizeof pre);
    memset(suf, 0, sizeof suf);
    pre[n - 1] = suf[0] = n;
    vector<int>res(n);
    int pos = 0;
    for (int i = n - 2; i >= 0; --i) {
        pre[i] = query(0, i);
        if (pre[i] == 0) {
            pos = i + 1;
            break;
        }
    }
    for (int i = 1; i <= pos; i++) suf[i] = query(i, n - 1);
    set<int>st;
    for (int i = 0; i < n; i++) st.insert(i);
    res[pos] = 0;
    st.erase(pos);
    int mx = pos, mn = pos;
    for (int vl = 1; vl < n; vl++) {
        if (pre[mx] > vl && suf[mn] > vl) {
            int p = *st.upper_bound(mn);
            res[p] = vl;
            st.erase(p);
        }
        else if (pre[mx] == vl) {
            int l = mx, r = n - 2, ans = n - 1, mid = 0;
            while (l <= r) {
                mid = (l + r) >> 1;
                if (pre[mid] == vl) ans = mid + 1, l = mid + 1;
                else r = mid - 1;
            }
            res[ans] = vl;
            st.erase(ans);
            mx = ans;
        }
        else {
            int l = 1, r = mn, ans = 0, mid = 0;
            while (l <= r) {
                mid = (l + r) >> 1;
                if (suf[mid] == vl) ans = mid - 1, r = mid - 1;
                else l = mid + 1;
            }
            res[ans] = vl;
            st.erase(ans);
            mn = ans;
        }
    }
    return res;
}
