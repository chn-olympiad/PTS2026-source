#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

ll C, T;

void init(int c, int t) {
    C = c, T = t;
}

vector<int> perm(int n) {
    vector<int> ans;
    for (ll i = 1; i <= n; i++) ans.emplace_back(-1);
    if (C == 9 || C == 10) {
        ans[0] = 0;
        ll pos = 0, lst = 1, st = 1;
        for (ll i = 1; i < n; i++) {
            ll v = query(0, i);
            if (v != lst) {
                ans[i] = v - 1;
                for (ll j = st; j < v - 1; j++) {
                    while (ans[pos] != -1) ++ pos;
                    ans[pos] = j;
                }
                st = v;
            }
            lst = v;
        }
        return ans;
    }
}
