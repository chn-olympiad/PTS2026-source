#include <bits/stdc++.h>
#include "perm.h"

#define fst first
#define snd second

const long long IMX = 1ll << 30;
const long long LMX = 1ll << 60;
const long long MOD1 = 998244353;
const long long MOD2 = 1000000007;
const long long MOD3 = 1000000009;

using namespace std;
using ll = long long;
using ld = long double;
const int N = 30005;
int Testid, T, n;
int ans[N];
map <pair <int, int>, int> q;
void init(int c, int t) { Testid = c, T = t; }
int qry(int l, int r) {
    if (q.find({l, r}) != q.end()) return q[{l, r}];
    return q[{l, r}] = query(l, r);
}
int find0() {
    int l = 0, r = n - 1, res = -1;
    while (l <= r) {
        int mid = l + r >> 1;
        if (qry(l, mid)) r = (res = mid) - 1;
        else l = mid + 1;
    }
    return res;
}
int find1(int p) {
    int l = 0, r = p - 1, res = -1; 
    while (l <= r) {
        int mid = l + r >> 1;
        if (qry(mid, p) > 1) l = (res = mid) + 1;
        else r = mid - 1;
    }
    if (res != -1) return res;
    l = p + 1, r = n - 1;
    while (l <= r) {
        int mid = l + r >> 1;
        if (qry(p, mid) > 1) r = (res = mid) - 1;
        else l = mid + 1;
    } 
    return res;
}
int find(int x, int s, int t) {
    if (qry(s, t) > x) return -1;
    int l = 0, r = s - 1, res = -1;
    while (l <= r) {
        int mid = l + r >> 1;
        if (qry(mid, t) > x) l = (res = mid) + 1;
        else r = mid - 1;
    }
    if (res != -1) return res;
    l = t + 1, r = n - 1;
    while (l <= r) {
        int mid = l + r >> 1;
        if (qry(s, mid) > x) r = (res = mid) - 1;
        else l = mid + 1;
    }
    return res;
}
vector <int> perm(int len) {
    n = len, q.clear();
    vector <int> res;
    set <int> S;
    for (int i = 0; i < n; i++) ans[i] = -1;
    int pos0 = find0(), pos1 = find1(pos0), l = min(pos0, pos1), r = max(pos0, pos1);
    ans[pos0] = 0, ans[pos1] = 1;
    for (int i = l + 1; i < r; i++) S.insert(i);
    for (int i = 2; i < n; i++) {
        int p = find(i, l, r);
        if (p != -1) {
            ans[p] = i;
            for (int j = p + 1; j < l; j++) S.insert(j);
            for (int j = r + 1; j < p; j++) S.insert(j);
            l = min(l, p), r = max(r, p);
        }
        else ans[*S.begin()] = i, S.erase(S.begin());
    }
    for (int i = 0; i < n; i++) res.push_back(ans[i]);
    return res;
}