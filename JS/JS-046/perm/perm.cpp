#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

bool Rand;
bool TypeB;

void init(int c, int t) {
    TypeB = (c == 11 || c == 12);
    Rand = (c == 13 || c == 14);
    return;
}

map<pair<int, int>, int> vis;

int query0(int l, int r) {
    if (vis.count({l, r})) return vis[{l, r}];
    // cerr << "query0 " << l << " " << r << endl;
    return vis[{l, r}] = query(l, r);
}

vector<int> perm(int n) {
    // cerr << "perm " << n << endl;
    vis.clear();
    set<int> unused;
    for (int i = 0; i < n; i++) unused.insert(i);
    vector<int> ans(n, -1);
    int l = 0, r = n - 1, pos0 = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (query0(0, mid)) pos0 = mid, r = mid - 1;
        else l = mid + 1;
    }
    ans[pos0] = 0;
    unused.erase(pos0);
    // cerr << "pos0 = " << pos0 << endl;
    int L = pos0, R = pos0;
    int cur = 1;
    while (cur < n) {
        int pos = -1;
        if (TypeB) {
            if (L == 0) pos = R + 1;
            else if (R == n - 1) pos = L - 1;
            else if (query0(L - 1, R) >= cur + 1) pos = L - 1;
            else pos = R + 1;
        } else {
            if (query0(0, R) >= cur + 1) {
                if (Rand) {
                    int l = 0, r = L - 1;
                    while (l <= r) {
                        int mid = (l + r) / 2;
                        if (query0(mid, R) >= cur + 1) l = mid + 1, pos = mid;
                        else r = mid - 1;
                    }
                } else {
                    int k = 1;
                    while (L - k >= 0 && query0(L - k, R) < cur + 1) k *= 2;
                    pos = L - (k / 2 + 1);
                    while (pos >= 0 && query0(pos, R) < cur + 1) pos--;
                }
            } else {
                if (Rand) {
                    int l = R + 1, r = n - 1;
                    while (l <= r) {
                        int mid = (l + r) / 2;
                        if (query0(L, mid) >= cur + 1) r = mid - 1, pos = mid;
                        else l = mid + 1;
                    }
                } else {
                    int k = 1;
                    while (R + k < n && query0(L, R + k) < cur + 1) k *= 2;
                    pos = R + (k / 2 + 1);
                    while (pos < n && query0(L, pos) < cur + 1) pos++;
                }
            }
        }
        // assert(pos != -1);
        // cerr << "pos of " << cur << " = " << pos << endl;
        ans[pos] = cur;
        unused.erase(pos);
        int tt = (TypeB ? cur + 1 : query0(min(L, pos), max(pos, R)));
        // cerr << min(L, pos) << " " << max(pos, R) << endl;
        auto it = unused.lower_bound(min(L, pos));
        for (int v = cur + 1; v < tt; v++) {
            ans[*it] = v;
            it = unused.erase(it);
        }
        // for (int i = min(L, pos), v = cur + 1; i <= max(pos, R) && v < tt; i++) {
        //     if (ans[i] == -1) {
        //         ans[i] = v;
        //         v++;
        //     }
        // }
        cur = tt;
        L = min(L, pos);
        R = max(R, pos);
    }
    // for (int i : ans) cerr << i << " "; cerr << endl;
    return ans;
}
/*
1.如何不用开头的二分
2.如何规避query(0,R)的判断

current score 82.84 (Estimate)

int calc(int n) {
    return n + n / 3;
}

double scr(int a, int m) {
    double ans = 0;
    if (a == 1) {
        if (m <= 100) ans = 1;
        else if (m <= 200) ans = 1 - sqrt(m - 100) / 50;
        else if (m <= 4950) ans = 0.8 - sqrt(m - 200) / 170;
    } else {
        if (m <= 30000) ans = 1;
        else if (m <= 30015) ans = 1 - 7. * (m - 30000) / 5 / (5 * m - 149991);
        else if (m <= 60000) ans = 0.75 - sqrt(m - 30015) / 700;
        else ans = 0.5 - sqrt(m - 60000) / 2500;
    }
    return ans;
}

int main() {
    cout << 15 + 25 * scr(1, calc(100)) + 20 + 30 * scr(2, calc(30000)) + 10 * scr(2, 30015) << endl;
    return 0;
}
*/