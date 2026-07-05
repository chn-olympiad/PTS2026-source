#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

const int N = 60100;

int tid, T;
void init(int c, int t) {tid = c, T = t;}

int n;
vector<int> ans;

map<pair<int, int>, int> Mp;
int Q(int l, int r) {
    if(Mp.find({l, r}) == Mp.end()) Mp[{l, r}] = query(l, r);
    return Mp[{l, r}];
}

void sub_A() {
    ans[0] = 0;
    int mex = 1, pos = 1;
    for(int i = 1; i < n; i++) {
        int mex_ = query(0, i);
        if(mex_ > mex) ans[i] = mex;
        for(int x = mex + 1; x < mex_; x++) {
            while(ans[pos] != -1) pos++;
            ans[pos] = x;
        }
        mex = mex_;
    }
}

pair<int, int> find(int L, int R, int mex) { // id, mex_
    int l, r;
    if(mex == 0) l = 0, r = n - 1;
    else if(L == 0) l = R + 1, r = n - 1;
    else if(R == n - 1) l = 0, r = L - 1;
    else if(Q(0, R) > mex) l = 0, r = L - 1;
    else l = R + 1, r = n - 1;
    if(r < L) {
        while(l < r) {
            int mid = l + r + 1 >> 1;
            if(Q(mid, R) > mex) l = mid;
            else r = mid - 1;
        }
        return {l, Q(l, R)};
    } else {
        while(l < r) {
            int mid = l + r >> 1;
            if(Q(L, mid) > mex) r = mid;
            else l = mid + 1;
        }
        return {l, Q(L, l)};
    }
}

void sub_B() {
    int k = find(0, 0, 0).first;
    ans[k] = 0;
    int mex = 1;
    int l = k, r = k;
    bool dr = (l == 0);
    while(1) {
        int mex_;
        if(dr) {
            r++; mex_ = Q(l, r);
            if(mex_ == mex) dr = 0;
            else if(mex_ == mex + 1) ans[r] = mex;
            else ans[l] = mex + 1, ans[r] = mex;
        } else {
            l--; mex_ = Q(l, r);
            if(mex_ == mex) dr = 1;
            else if(mex_ == mex + 1) ans[l] = mex;
            else ans[r] = mex + 1, ans[l] = mex;
        }
        if(l == 0) dr = 1;
        if(r == n - 1) dr = 0;
        mex = mex_;
        if(l == 0 && r == n - 1) return;
    }
}

int ne[N], pre[N];
void Else() {
    for(int i = 0; i < n - 1; i++) ne[i] = i + 1;
    for(int i = 1; i < n; i++) pre[i] = i - 1;
    auto tmp = find(0, 0, 0);
    int L = tmp.first, R = tmp.first, mex = 1;
    ans[L] = 0;
    while(1) {
        tmp = find(L, R, mex);
        int id = tmp.first, mex_ = tmp.second;
        ans[id] = mex;
        if(id < L) {
            L = id;
            int pos = L + 1;
            for(int x = mex + 1; x < mex_; x++) {
                while(ans[pos] != -1) pos = ne[pos];
                ans[pos] = x, ne[pre[pos]] = ne[pos], pre[ne[pos]] = pre[pos];
            }
        } else {
            R = id;
            int pos = R - 1;
            for(int x = mex + 1; x < mex_; x++) {
                while(ans[pos] != -1) pos = pre[pos];
                ans[pos] = x, ne[pre[pos]] = ne[pos], pre[ne[pos]] = pre[pos];
            }
        }
        mex = mex_;
        if(L == 0 && R == n - 1) return;
    }
}

vector<int> perm(int nn) {
    n = nn;
    ans.clear(), ans.resize(n, -1);
    Mp.clear();
    if(tid == 9 || tid == 10) sub_A();
    else if(tid == 11 || tid == 12) sub_B();
    else Else();
    return ans;
}