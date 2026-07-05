#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

int n, mx;
set<int> pos;

void init(int c, int t) {
    return;
}

int find_0() {
    int l = 0, r = n - 1, ret = r;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(query(0, mid)) ret = mid, r = mid - 1;
        else l = mid + 1;
    }
    return ret;
}

int find_l(int x, int y, int z) {
    int l = y, r = z, ret = l;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(query(mid, z) > x) ret = mid, l = mid + 1;
        else r = mid - 1;
    }
    return ret;
}

int find_r(int x, int y, int z) {
    int l = y, r = z, ret = r;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(query(y, mid) > x) ret = mid, r = mid - 1;
        else l = mid + 1;
    }
    return ret;
}

vector<int> perm(int x) {
    n = x;
    pos.clear();
    for(int i = 0; i <= n - 1; ++i) pos.insert(i);
    vector<int> ret;
    ret.resize(n);
    int l = find_0(), r = l;
    ret[l] = 0;
    pos.erase(l);
    mx = 0;
    for(int i = 1; i <= n - 1; ++i) {
        if(i <= mx) continue;
        if(query(l, n - 1) > i) {
            r = find_r(i, l, n - 1);
            ret[r] = i;
            pos.erase(r);
        }
        else {
            l = find_l(i, 0, r);
            ret[l] = i;
            pos.erase(l);
        }
        mx = query(l, r) - 1;
        for(int j = i + 1; j <= mx; ++j) {
            auto it = pos.lower_bound(l);
            ret[*it] = j;
            pos.erase(it);
        }
    }
    return ret;
}
