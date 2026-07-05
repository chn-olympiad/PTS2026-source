#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

#define file(name) freopen(#name".in", "r", stdin), freopen(#name".out", "w", stdout)
#define _f(i, a, b) for(int i = a; i <= b; i++)
#define _d(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;
using pii = pair<int, int>;
#define fi first
#define se second
#define all(container) container.begin(), container.end()

bool flgA = 0, flgB = 0, flgC = 0;

void init(int c, int t) {
    if(c == 9 || c == 10) flgA = 1;
    if(c == 11 || c == 12) flgB = 1;
    if(c == 13 || c == 14) flgC = 1;
    return;
}

constexpr int N = 3e4 + 5;

struct dsu {
    int fa[N], _n;
    void init(int n) { _n = n, iota(fa, fa + n + 1, 0); }
    int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
    bool merge(int x, int y) {
        x = find(x), y = find(y);
        if(x == y) return 0;
        return fa[x] = y, 1;
    }
    void del(int x) { assert(x != _n); merge(x, x + 1); }
} ds;

vector<int> perm(int n) {
    ds.init(n);
    vector<int> p(n, 0);
    vector<pii> rg(n, make_pair(0, 0));
    int l = 0, r = n - 1, pos = n - 1;
    if(!flgA) {
        while(l <= r) {
            int mid = (l + r) >> 1;
            if(query(0, mid) != 0) pos = mid, r = mid - 1;
            else l = mid + 1;
        }
    } else pos = 0;
    l = r = pos;
    int now = 1;
    if(flgB) {
        while(1) {
            if(l == 0) p[++r] = now;
            else if(r == n - 1) p[--l] = now;
            else {
                if(query(l - 1, r) > now) p[--l] = now;
                else p[++r] = now;
            }
            ++now;
            if(now == n) break;
        }
        return p;
    }
    ds.del(pos);
    while(1) {
        bool d = 0;
        if(l == 0) d = 1;
        else if(r == n - 1) d = 0;
        else {
            if(query(0, r) > now) d = 0;
            else d = 1;
        }
        if(!d) {
            if(flgC) {
                int L = 0, R = l - 1, k = -1, i = 0;
                while(L <= R) {
                    int mid = (L + R) >> 1, kk = query(mid, r);
                    if(kk > now) L = mid + 1, i = mid, k = kk;
                    else R = mid - 1;
                }
                l = i, p[i] = now;
                ds.del(i);
                int ps = ds.find(i);
                _f(j, now + 1, k - 1) {
                    p[ps] = j;
                    ds.del(ps);
                    ps = ds.find(ps);
                }
                now = k;
            } else {
                _d(i, l - 1, 0) if(int k = query(i, r); k > now) {
                    l = i, p[i] = now;
                    ds.del(i);
                    int ps = ds.find(i);
                    _f(j, now + 1, k - 1) {
                        p[ps] = j;
                        ds.del(ps);
                        ps = ds.find(ps);
                    }
                    now = k;
                    break;
                }
            }
        } else {
            if(flgC) {
                int L = r + 1, R = n - 1, k = -1, i = n - 1;
                while(L <= R) {
                    int mid = (L + R) >> 1, kk = query(l, mid);
                    if(kk > now) R = mid - 1, i = mid, k = kk;
                    else L = mid + 1;
                }
                r = i, p[i] = now;
                ds.del(i);
                int ps = ds.find(l);
                _f(j, now + 1, k - 1) {
                    p[ps] = j;
                    ds.del(ps);
                    ps = ds.find(ps);
                }
                now = k;
            } else {
                _f(i, r + 1, n - 1) if(int k = query(l, i); k > now) {
                    r = i, p[i] = now;
                    ds.del(i);
                    int ps = ds.find(l);
                    _f(j, now + 1, k - 1) {
                        p[ps] = j;
                        ds.del(ps);
                        ps = ds.find(ps);
                    }
                    now = k;
                    break;
                }
            }
        }
        if(now == n) break;
    }
    return p;
}