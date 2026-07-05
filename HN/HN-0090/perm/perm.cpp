#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> pre(n), suf(n), dw(n);
    int id = -1;
    for (int i = n - 1; i; i--) {
        id = i;
        suf[i] = query(0, i - 1);
        if (!suf[i]) {
            break;
        }
    }
    for (int i = id; i < n; i++) {
        pre[i] = 0;
    }
    for (int i = 0; i < id; i++) {
        pre[i] = query(i + 1, n - 1);
    }
    // for (int i = 0; i < n - 1; i++) {
    //     pre[i] = query(i + 1, n - 1);
    // }
    // for (int i = 1; i < n; i++) {
    //     suf[i] = query(0, i - 1);
    // }
    std::vector<int> ans(n, -1), vis(n, 0), nts;
    ans[0] = pre[0], ans[n - 1] = suf[n - 1];
    vis[ans[0]] = vis[ans[n - 1]] = 1;
    for (int i = 1; i < n; i++) {
        if (pre[i] != pre[i - 1]) {
            ans[i] = pre[i];
            vis[ans[i]] = 1;
        }
    }
    for (int i = 0; i < n - 1; i++) {
        if (suf[i] != suf[i + 1]) {
            ans[i] = suf[i];
            vis[ans[i]] = 1;
        }
    }
    for (int i = 0; i < n; i++) {
        if (!vis[i]) {
            nts.push_back(i);
        }
    }
    std::vector<std::pair<int, int> > tp;
    for (int i = 0; i < n; i++) {
        if (ans[i] == -1) {
            dw[i] = std::max(pre[i], suf[i]);
            tp.emplace_back(-1 * dw[i], i);
        }
    }
    std::sort(tp.begin(), tp.end());
    for (int i = 0; i < tp.size(); i++) {
        ans[tp[i].second] = nts.back();
        nts.pop_back();
    }
    return ans;
}
