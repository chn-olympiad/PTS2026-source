#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int cc;

void init(int c, int t) {
    cc = c;
    return;
}

int a[30005];

#define pii pair<int, int>
#define fi first
#define se second

std::map<pii, int> mp;

inline int ask(int l, int r) {
    if (mp[pii{l, r}]) return mp[pii{l, r}] - 1;
    mp[pii{l, r}] = query(l, r) + 1;
    return mp[pii{l, r}] - 1;
}

int fa[30005];

inline int find(int x) {
    if (x == fa[x]) return x;
    return fa[x] = find(fa[x]);
}

std::vector<int> perm(int n) {
    mp.clear();
   // for (int i = 0; i < n; i++) a[i] = -1;
    for (int i = 0; i <= n; i++)
        fa[i] = i;
    int l = 0, r = n - 2, p0 = n - 1, p1;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (ask(0, mid) == 0) l = mid + 1;
        else p0 = mid, r = mid - 1;
    }
    int now = ask(0, p0);
    if (now != 1) {
        l = 1, r = p0 - 1, p1 = 0;
        while (l <= r) {
            int mid = (l + r) >> 1;
            int t = ask(mid, p0);
            if (t == 1) r = mid - 1;
            else p1 = mid, l = mid + 1, now = t;
        }
    }
    else {
        l = p0 + 1, r = n - 1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            int t = ask(p0, mid);
            if (t == 1) l = mid + 1;
            else p1 = mid, r = mid - 1, now = t;
        }
    }
    a[p0] = 0, a[p1] = 1;
    fa[p0] = p0 + 1, fa[p1] = p1 + 1;
    int ll = p0, rr = p1;
    if (ll > rr) std::swap(ll, rr);
    // tian shu
    int up = now;
    now = 1;
    for (int i = find(ll + 1); i < rr; i = find(fa[i])) {
        if (now == up - 1) break;
        //if (a[i] != -1) continue;
        a[i] = ++now;
        fa[i] = i + 1;
    }
    now++;
    while (1) {
        if (now == n) break;
        int tmp = ask(0, rr), pp;
        if (tmp != now) {
            l = 1, r = ll - 1, pp = 0;
            while (l <= r) {
                int mid = (l + r) >> 1;
                int t = ask(mid, rr);
                if (t == now) r = mid - 1;
                else pp = mid, l = mid + 1, tmp = t;
            }
        }
        else {
            l = rr + 1, r = n - 1;
            while (l <= r) {
                int mid = (l + r) >> 1;
                int t = ask(ll, mid);
                if (t == now) l = mid + 1;
                else pp = mid, r = mid - 1, tmp = t;
            }
        }
        a[pp] = now;
        fa[pp] = pp + 1;
        ll = std::min(ll, pp), rr = std::max(rr, pp);
        for (int i = find(ll + 1); i < rr; i = find(fa[i])) {
            if (now == tmp - 1) break;
           // if (a[i] != -1) continue;
            a[i] = ++now;
            fa[i] = i + 1;
        }
        now++;
    }
    std::vector<int> v;
    for (int i = 0; i < n; i++)
        v.push_back(a[i]);
    return v;
}