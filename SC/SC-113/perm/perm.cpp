#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int c, T, j;
vector <int> vl, vr;
vector <int> vis, ans;

void init(int C, int t) {
    c = C, T = t;
}

void popL() {
    int x = vl.back(); vl.pop_back();
    for (int i = x + 1; i < vl.back(); i++) {
        while (vis[j]) j--;
        ans[i] = j, vis[j] = 1;
    }
}
void popR() {
    int x = vr.back(); vr.pop_back();
    for (int i = x - 1; i > vr.back(); i--) {
        while (vis[j]) j--;
        ans[i] = j, vis[j] = 1;
    }
}

vector <int> know;

int Query(int l, int r) {
    if (l == 0) {
        if (know[r] != -1) return know[r];
        return know[r] = query(l, r);
    }
    if (l == 0) return r - l + 1;
    if (know[l - 1] != -1) {
        if (know[l - 1] != 0) return 0;
        return query(l, r);
    }
    return query(l, r);
}

vector <int> perm(int n) {
    ans.resize(n);
    know.resize(n);
    vis.resize(n + 1);
    for (int i = 0; i <= n; i++) vis[i] = 0;
    for (int i = 0; i < n; i++) ans[i] = -1;
    for (int i = 0; i < n; i++) know[i] = -1;
    int p = 0;
    for (int i = n - 2; i >= 0; i--) {
        if (Query(0, i) == 0) {
            p = i + 1; break;
        }
    }
    ans[p] = 0;

    {
        int now = Query(0, p);
        for (int i = p + 1; i < n; i++) {
            if (i < n - 1) {
                int x = Query(0, i);
                if (x != now) ans[i] = now, now = x;
            } else {
                ans[i] = now;
            }
        }
    }

    {
        int now = Query(p, n - 1);
        for (int i = p - 1; i >= 0; i--) {
            if (i > 0) {
                int x = Query(i, n - 1);
                if (x != now) ans[i] = now, now = x;
            } else {
                ans[i] = now;
            }
        }
    }

    for (int i = 0; i < n; i++)
        if (ans[i] != -1) vis[ans[i]] = 1;
    vl.clear(), vr.clear();
    for (int i = p; i >= 0; i--)
        if (ans[i] != -1) vl.push_back(i);
    for (int i = p; i < n; i++)
        if (ans[i] != -1) vr.push_back(i);
    j = n - 1;
    while (vl.size() > 1 && vr.size() > 1) {
        (ans[vl.back()] > ans[vr.back()]) ? popL() : popR();
    }
    while (vl.size() > 1) popL();
    while (vr.size() > 1) popR();
    return ans;
}