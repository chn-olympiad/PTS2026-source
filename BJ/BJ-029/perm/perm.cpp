#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int subid, T;

void init(int c, int t) {
    subid = c, T = t;
    return;
}

vector<int> perm(int n) {
    int p = n - 2;
    vector<int> a(n), b(n), ans(n, -1), pos(n, -1);
    a[p] = query(0, p);
    while (p >= 0 && a[p]) {
        p--;
        a[p] = query(0, p);
    }
    int o = p + 1;
    ans[o] = 0;
    pos[0] = o;
    for (int i = o; i < n - 1; i++) {
        if (i == n - 2 || a[i] != a[i + 1]) {
            ans[i + 1] = a[i];
            pos[a[i]] = i + 1;
        }
    }
    for (int i = o; i > 0; i--) {
        b[i] = query(i, n - 1);
    }
    for (int i = o; i > 0; i--) {
        if (i == 1 || b[i] != b[i - 1]) {
            ans[i - 1] = b[i];
            pos[b[i]] = i - 1;
        }
    }
    deque<int> q;
    int mx = o, mn = o;
    for (int i = 1; i < n; i++) {
        if (pos[i] == -1) {
            int u = q.front();
            ans[u] = i, pos[i] = u;
            q.pop_front();
        } else if (mx < pos[i]) {
            for (int j = mx + 1; j < pos[i]; j++) {
                q.push_back(j);
            }
            mx = pos[i];
        } else if (mn > pos[i]) {
            for (int j = mn - 1; j > pos[i]; j--) {
                q.push_front(j);
            }
            mn = pos[i];
        }
    }
    return ans;
}
