// 45pts

#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int C, N;
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

void init(int c, int t) {
    C = c;
}

unordered_map<int, int> mp;

int qu(int l, int r) {
    if(mp.count(l * N + r)) return mp[l * N + r];
    // cout << l << ' ' << r << '\n';
    return mp[l * N + r] = query(l, r);
}

vector<int> perm(int n) {
    N = n;
    mp.clear();
    vector<int> ans(n, -1);
    set<int> pos, pos2;
    for(int i = 0; i < n; i++) pos.insert(i), pos2.insert(i);
    int l, r, mid;
    for(l = 0, r = n - 1; l <= r; qu(l, mid) ? r = mid - 1 : l = mid + 1) {
        mid = l + r >> 1;
        // cout << l <<' ' << r <<'\n';
    }
    ans[l] = 0;
    pos.erase(l), pos2.erase(n - l);
    int L = l, R = l;
    for(int i = 1; i < n; i++) {
        if(query(0, R) > i) {
            l = 0, r = R;
            for(; l <= r; qu(mid, R) > i ? l = mid + 1 : r = mid - 1) {
                mid = l + r >> 1;
                //cout << l << ' ' << r << '\n';
            }
            --l;
            int p = *pos.lower_bound(l);
            // while(~ans[l] && l < n - 1) ++l;
            ans[p] = i;
            pos.erase(p), pos2.erase(n - p);
        } else {
            l = L, r = n - 1;
            for(; l <= r; qu(L, mid) > i ? r = mid - 1 : l = mid + 1) {
                mid = l + r >> 1;
                // cout << l <<' ' << r << '\n';
            }
            ++r;
            int p = *pos2.lower_bound(n - r);
            // while(~ans[r] && r) --r;
            ans[n - p] = i;
            pos.erase(n - p), pos2.erase(p);
        }
        // cout << l << ' ' << r << '\n';
        if(l < R) L = min(l, L);
        else R = max(R, l);
    }
    return ans;
}

/*
0 1
6
4 2 3 5 0 1
*/
