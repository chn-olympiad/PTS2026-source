#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

unordered_map<int,int> mp;
void init(int c, int t) {
    return;
}

// l * n + r;
int query_temp(int n, int l, int r) {
    if (mp.find(l * n + r) != mp.end()) return mp[l*n + r];
    else {
        mp[l * n + r] = query(l, r);
        return mp[l * n + r];
    }
}

int find_zero(int n) {
    int l = -1, r = n - 1;
    while (l + 1 != r) {
        // cerr << "FIND_ZERO: " << l << ' ' << r << '\n';
        int mid = (l + r) >> 1;
        int mex = query_temp(n, 0, mid);
        if (mex) r = mid;
        else l = mid;
    }
    // cerr << "FOUND_ZERO: " << l << '\n';
    return r;
}

int history_checkIn = 0;
int find_x(int n, int x, int L, int R) {
    // check left or right
    int in;
    if (L == 0) in = 1;
    else if (R == n - 1) in = 0;
    else {
        if (history_checkIn > x) in = 0;
        else {
            int mex = query_temp(n, 0, R);
            history_checkIn = mex;
            if (mex > x) in = 0;
            else in = 1;
        }
    }
    // cerr << "CHECKED_IN: " << in << '\n';
    if (in == 0) {
        // 倍增
        int delta = 1, lastd = 0;
        while (true) {
            if (delta > L) delta = L;
            int cl = L - delta, mex = query_temp(n, cl, R);
            if (mex > x) break;
            else lastd = delta, delta <<= 1;
        }
        // cerr << "MULT_OVER\n";
        // 二分
        int efl = L - delta, efr = L - lastd;
        while (efl + 1 < efr) {
            int efm = (efl + efr) >> 1;
            if (query_temp(n, efm, R) > x) efl = efm;
            else efr = efm;
        }
        // cerr << "HALF_OVER\n";
        return efl;
    } else {
        int delta = 1, lastd = 0;
        while (true) {
            if (R + delta > n - 1) delta = n - 1 - R;
            int cR = R + delta, mex = query_temp(n, L, cR);
            if (mex > x) break;
            else lastd = delta, delta <<= 1;
        }
        // 二分
        int efl = R + lastd, efr = R + delta;
        while (efl + 1 < efr) {
            int efm = (efl + efr) >> 1;
            if (query_temp(n, L, efm) > x) efr = efm;
            else efl = efm;
        }
        return efr;
    }
}

std::vector<int> perm(int n) {
    // find zero
    history_checkIn = 0;
    mp.clear();
    mp[n-1] = n;
    int arg_zero = find_zero(n);
    vector<int> key_val, key_arg, key_l;
    vector<int> found(n); found[0] = 1;
    key_val.emplace_back(0), key_arg.emplace_back(arg_zero), key_l.emplace_back(arg_zero);
    int fv = 1;
    int ul = arg_zero, ur = arg_zero;
    while (fv <= n - 1) {
        // cerr << "NOW_PRE_FIND: " << fv << '\n';
        int nxa = find_x(n, fv, ul, ur);
        // cerr << "FOUND_IT_IN: " << nxa << '\n';
        key_val.emplace_back(fv); key_arg.emplace_back(nxa);
        found[fv] = 1;
        fv = query_temp(n, min(ul, nxa), max(ur, nxa));
        ul = min(ul, nxa), ur = max(ur, nxa), key_l.emplace_back(ul);
    }
    vector<int> ans(n, -1), nxp(n);
    for (int i = 0; i < n; ++i) nxp[i] = i;
    auto find = [&](int x, auto&& self) -> int {
        return x == nxp[x] ? x : nxp[x] = nxp[self(nxp[x], self)];
    };
    auto merge = [&](int x, int y) {
        x = find(x, find), y = find(y, find);
        nxp[x] = y;
    };
    for (int i = 0; i < key_val.size(); ++i)
        ans[key_arg[i]] = key_val[i], merge(key_arg[i], (key_arg[i] + 1) % n);
    int ptr = 1;
    for (int i = 0; i < n; ++i) {
        if (found[i]) continue;
        int pos;
        if (i > key_val.back()) pos = find(0, find);
        else pos = find(key_l[lower_bound(key_val.begin(), key_val.end(), i) - key_val.begin() - 1], find);
        ans[pos] = i;
        merge(pos, (pos + 1) % n);
    }
    return ans;
}