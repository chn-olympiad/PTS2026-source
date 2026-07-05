#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {

}
const int N = 30010;
int le[N], ri[N];
unordered_map<int, int> mp;
int id(int l, int r) {
    return l * N + r;
}
int ask(int x, int y) {
    if(!mp.count(id(x, y))) {
        return mp[id(x, y)] = query(x, y);
    }
    else {
        return mp[id(x, y)];
    }
}
std::vector<int> perm(int n) {
    mp.clear();
    vector<int> ans; ans.resize(n);
    for(int i = 0; i < n; i++) ans[i] = le[i] = ri[i] = -1;
    int l = 0, r = n - 1, pos0 = -1, pos1 = -1;
    while(l <= r) {
        int mid = l + r >> 1;
        if(ask(l, mid)) r = mid - 1, pos0 = mid;
        else l = mid + 1;
    }
    ans[pos0] = 0;
    if(ask(0, pos0) > 1) {
        int l = 0, r = pos0 - 1;
        while(l <= r) {
            int mid = l + r >> 1;
            if(ask(mid, pos0) == 1) r = mid - 1;
            else l = mid + 1, pos1 = mid;
        }
    }
    else {
        int l = pos0 + 1, r = n - 1;
        while(l <= r) {
            int mid = l + r >> 1;
            if(ask(pos0, mid) > 1) r = mid - 1, pos1 = mid;
            else l = mid + 1;
        }
    }
    ans[pos1] = 1;
    assert(pos0 != pos1);
    int mi = min(pos0, pos1), mx = max(pos0, pos1);
    for(int i = 2; i < n; i++) {
        if(ask(mi, mx) == i) {
            int pos;
            if(ask(mi, n - 1) == i) {
                int l = 0, r = mi - 1;
                while(l <= r) {
                    int mid = l + r >> 1;
                    if(ask(mid, mx) == i) r = mid - 1;
                    else l = mid + 1, pos = mid;
                }
            }
            else {
                int l = mx + 1, r = n - 1;
                while(l <= r) {
                    int mid = l + r >> 1;
                    if(ask(mi, mid) == i) l = mid + 1;
                    else r = mid - 1, pos = mid;
                }
            }
            ans[pos] = i;
            mi = min(mi, pos); mx = max(mx, pos);
        }
        else {
            le[i] = mi + 1, ri[i] = mx - 1;
        }
    }
    int prel = 0, prer = 0, prep = 0;
    for(int i = 2; i < n; i++) if(le[i] != -1) {
        if(le[i] == prel && ri[i] == prer) {
            while(ans[prep] != -1) prep++; ans[prep] = i;
            prel = le[i], prer = ri[i];
            continue;
        }
        for(int j = le[i]; j <= ri[i]; j++) if(ans[j] == -1) {
            ans[j] = i; prep = j; prel = le[i]; prer = ri[i];
            break;
        }
    }
    return ans;
}