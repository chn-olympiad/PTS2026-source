#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
#define pii pair<ll, ll>
#define ALL(v) (v).begin(), (v).end()
#define rep(i, a, b) for(ll i = (a); i <= (b); ++i)
#define per(i, a, b) for(ll i = (a); i >= (b); --i)
template <class T>
using Ve = vector<T>;
int typ, n;
void init(int c, int t) {
    typ = c;
    return;
}
mt19937 rnd(108432);
map<pii, int> mp;
int myquery(int l, int r) {
    if(mp.count({l, r})) return mp[{l, r}];
    return mp[{l, r}] = query(l, r);
}
namespace SC {
    Ve<int> solve(int p0) {
        Ve<int> ans(n, -1); ans[p0] = 0;
        int l = p0, r = p0, val = 1;
        while(r - l + 1 != n) {
            // cout << l << " " << r << endl;
            if(myquery(0, r) > val) {
                int ql = 0, qr = l - 1, pos = 0, now = 0;
                while(ql <= qr) {
                    int mid = (ql + qr) >> 1, tmp = myquery(mid, r);
                    if(tmp > val) pos = mid, now = tmp, ql = mid + 1;
                    else qr = mid - 1;
                }
                ans[pos] = val, l = pos;
                pii seg = {l, r};
                rep(i, val + 1, now - 1) {
                    while(~ans[seg.first]) ++seg.first;
                    ans[seg.first] = i;
                }
                val = now;
            }
            else {
                int ql = r + 1, qr = n - 1, pos = 0, now = 0;
                while(ql <= qr) {
                    int mid = (ql + qr) >> 1, tmp = myquery(l, mid);
                    if(tmp > val) pos = mid, now = tmp, qr = mid - 1;
                    else ql = mid + 1;
                }
                ans[pos] = val, r = pos;
                pii seg = {l, r};
                rep(i, val + 1, now - 1) {
                    while(~ans[seg.first]) ++seg.first;
                    ans[seg.first] = i;
                }
                val = now;
            }
        }
        return ans;
    }
}
namespace SB {
    Ve<int> solve(int p0) {
        Ve<int> ans(n, -1); ans[p0] = 0;
        int l = p0, r = p0, val = 1;
        rep(i, 1, n - 1) {
            if(l > 0 && r < n - 1) {
                if(query(l - 1, r) > val) ans[l - 1] = val, ++val, --l;
                else ans[r + 1] = val, ++val, ++r;
            }
            else {
                if(l == 0) ans[r + 1] = val, ++val, ++r;
                else ans[l - 1] = val, ++val, --l;
            }
        }
        return ans;
    }
}
Ve<int> perm(int _n) {
    mp.clear();
    n = _n;
    int p0;
    if(9 <= typ && typ <= 10) p0 = 0;
    else {
        p0 = n - 1;
        int l = 0, r = n - 1;
        while(l <= r) {
            int mid = (l + r) >> 1;
            if(myquery(0, mid) > 0) p0 = mid, r = mid - 1;
            else l = mid + 1;
        }
    }
    if(13 <= typ && typ <= 14) return SC :: solve(p0);
    if(11 <= typ && typ <= 12) return SB :: solve(p0);
    Ve<int> ans(n, -1); ans[p0] = 0;
    int l = p0, r = p0, val = 1;
    pii seg = {0, 0};
    while(r - l + 1 != n) {
        // cout << l << " " << r << endl;
        int dir = rnd() & 1, tl = l, tr = r;
        while(1) {
            if(!dir && l == 0) dir = 1;
            if(dir && r == n - 1) dir = 0;
            if(!dir) {
                --l;
                int tmp = myquery(l, r);
                if(tmp > val) break;
            }
            else {
                ++r;
                int tmp = myquery(l, r);
                if(tmp > val) break;
            }
            dir ^= 1;
        }
        if(dir == 0) r = tr;
        else l = tl;
        int now = myquery(l, r); 
        if(dir == 0) ans[l] = val;
        else ans[r] = val;
        seg = {l, r};
        rep(i, val + 1, now - 1) {
            while(~ans[seg.first]) ++seg.first;
            ans[seg.first] = i;
        }
        val = now;
    }
    // rep(i, 0, n - 1) cout << ans[i] << " ";
    // cout << endl;
    return ans;
}

/*
g++ -std=c++14 -O2 -Wall -Wextra grader.cpp -o grader && ./grader
*/