#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

void init(int c, int t) {}

vector<int> perm(int n) {
    vector<int> pre(n), suf(n);
    int pos = n - 1;
    for (int i = 0; i < n - 1; i++) {
        pre[i] = query(i + 1, n - 1);
        if (!pre[i]) {
            pos = i;
            for (int j = n - 1; j > i; j--) {
                suf[j] = query(0, j - 1);
            }
            break;
        }
    }
    vector<int> ans(n, -1), vis(n);
    ans[0] = pre[0], ans[n - 1] = suf[n - 1];
    vis[pre[0]] = vis[suf[n - 1]] = 1;
    for (int i = 1; i < n - 1; i++) {
        if (pre[i] != pre[i - 1]) ans[i] = pre[i], vis[pre[i]] = 1;
        if (suf[i] != suf[i + 1]) ans[i] = suf[i], vis[suf[i]] = 1;
    }
    for (int l = 0, r = n - 1, i = n - 1; ; i--) {
        for (; ~i && vis[i]; i--);
        if (i < 0) break;
        for (; l < pos && ~ans[l]; l++);
        for (; r > pos && ~ans[r]; r--);
        ans[pre[l] > suf[r] ? l : r] = i;
    }
    return ans;
}

/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
./perm

*/