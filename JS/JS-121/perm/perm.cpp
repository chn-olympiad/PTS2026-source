#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int cas, T, n;
unordered_map<int, int> mp;
void init(int c, int t) {
    cas = c;
    T = t;
}
int ask(int l, int r) {
    if (mp.count(l*n+r)) return mp[l*n+r];
    return mp[l*n+r] = query(l, r);
}
void solve1(vector<int> &vec) {
    set<int> st;
    for (int i=0;i<n;i++) st.insert(i);
    int l, r;
    int L = 0, R = n-1;
    while (L < R) {
        int mid = L + R >> 1;
        if (ask(L, mid) != 0) R = mid;
        else L = mid + 1;
    }
    l = r = L;
    vec[L] = 0;
    st.erase(L);
    for (int i=1;i<n-1;i++) {
        if (r - l + 1 > i && ask(l, r) != i) {
            int x = *st.lower_bound(l);
            vec[x] = i;
            st.erase(x);
            continue;
        }
        if (r == n-1 || l > 0 && ask(0, r) != i) {
            L = 0; R = l-1;
            while (L < R) {
                int mid = L + R >> 1;
                if (ask(mid + 1, r) != i) L = mid + 1;
                else R = mid;
            }
            l = L;
            vec[L] = i;
            st.erase(L);
        } else {
            L = r+1; R = n-1;
            while (L < R) {
                int mid = L + R >> 1;
                if (ask(l, mid) != i) R = mid;
                else L = mid + 1;
            }
            r = L;
            vec[L] = i;
            st.erase(L);
        }
    }
    vec[*st.begin()] = n-1;
}
void solve2(vector<int> &vec) {
    int l = 0, r = n-1;
    for (int i=n-1;i>0;i--) {
        if (ask(l+1, r) == i) vec[l++] = i;
        else vec[r--] = i;
    }
    vec[l] = 0;
}
vector<int> perm(int n) {
    ::n = n;
    mp.clear();
    vector<int> vec(n, -1);
    if (cas >= 11 && cas <= 12) solve2(vec);
    else solve1(vec);
    return vec;
}