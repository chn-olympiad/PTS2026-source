#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define pb push_back
#define pr pair<int, int>

void init(int c, int t) {
    return;
}

vector<int> perm(int n) {
    vector<int> a(n, 0), vis(n, 0);
    for (int i = 0; i < n; i++) a[i] = -1;
    int lst = n, p = 0, lstpos = n;
    vector<pair<int, pr>> w;
    for (int i = n - 1; i > 0; i--) {
        int x = query(0, i - 1);
        if (x < lst) {
            w.pb({lst, {i + 1, lstpos - 1}});
            a[i] = lst = x;
            lstpos = i;
            vis[x] = 1;
            if (!x) {
                p = i;
                break;
            }
        }
    }
    vis[0] = 1;
    lst = n;
    lstpos = -1;
    for (int i = 0; i < p; i++) {
        int x = query(i + 1, n - 1);
        if (x < lst) {
            w.pb({lst, {lstpos + 1, i - 1}});
            a[i] = lst = x;
            lstpos = i;
            vis[x] = 1;
        }
    }
    w.pb({lst, {lstpos + 1, p - 1}});
    sort(w.begin(), w.end());
    for (int i = n - 1; i >= 0; i--) {
        if (vis[i]) continue;
        while (!w.empty() && w.back().second.first > w.back().second.second) w.pop_back();
        a[w.back().second.first] = i;
        w.back().second.first++;
    }
    return a;
}