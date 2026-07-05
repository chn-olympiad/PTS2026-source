#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
using LL = long long;
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());



void init(int c, int t) {
    return;
}

namespace sol {
    int n, L, R;
    map<pair<int, int>, int> mp;
    vector<int> ans;
    queue<int> qx;
    int qry(int l, int r) {
        pair<int, int> pr(l, r);
        if (mp.find(pr) != mp.end()) return mp[pr];
        return mp[pr] = query(l, r);
    }
    void search0() {
        int p;
        for (p = n - 1; ~p && qry(0, p); --p);
        L = R = p + 1;
    }
    void extend() {
        int x = min(qry(0, R), qry(L, n - 1)), p = -1;
        if (qry(0, R) == x) {
            int l = R + 1, r = n - 1;
            while (l < r) {
                int m = (l + r) >> 1;
                qry(0, m) == x ? l = m + 1 : r = m;
            }
            p = l;
            for (int i = R + 1; i < p; ++i) qx.push(i);
            R = p, ans[p] = x;
        } else {
            int l = 0, r = L - 1;
            while (l < r) {
                int m = (l + r + 1) >> 1;
                qry(m, n - 1) == x ? r = m - 1 : l = m;
            }
            p = l;
            for (int i = L - 1; i > p; --i) qx.push(i);
            L = p, ans[p] = x;
        }
        int y = min(qry(0, R), qry(L, n - 1));
        for (int i = x + 1; i < y; ++i) {
            int u = qx.front();
            ans[u] = i;
            qx.pop();
        }
    }
    void solve(int _n) {
        n = _n;
        ans.assign(n, -1);
        mp = map<pair<int, int>, int>();
        qx = queue<int>();
        mp[make_pair(0, n - 1)] = n;
        search0();
        ans[L] = 0;
        while (L > 0 || R < n - 1) extend();
    }
}

std::vector<int> perm(int n) {
    sol::solve(n);
    return sol::ans;
}
