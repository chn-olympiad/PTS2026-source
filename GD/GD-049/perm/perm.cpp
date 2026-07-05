#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> p(n, -1);
    std::vector<bool> vis(n, false);
    int l = 0, r = n - 1;
    p[l] = query(l + 1, r), p[r] = query(l, r - 1);
    vis[p[l]] = vis[p[r]] = true;
    int cur = n - 1;
    while(l < r) {
        if(p[l] < p[r]) {
            int i = r - 1, w;
            while(l < i && (w = query(l, i - 1)) >= p[r]) {
                while(vis[cur]) --cur;
                p[i] = cur, vis[cur] = true;
                --i;
            }
            if(l == i) break;
            r = i, p[r] = w, vis[w] = true;
        } else {
            int i = l + 1, w;
            while(i < r && (w = query(i + 1, r)) >= p[l]) {
                while(vis[cur]) --cur;
                p[i] = cur, vis[cur] = true;
                ++i;
            }
            if(i == r) break;
            l = i, p[l] = w, vis[w] = true;
        }
    }
    // for(int i = 0; i < n; i++) {
    //     std::cerr << p[i] << " \n"[i == n - 1];
    // }
    return p;
}
