#include "perm.h"

#include <cstdio>

constexpr int MAX_N = 30000 + 2;

int pt;

bool vis[MAX_N];

void init(int c, int t) {}

int getValue() {
    while (vis[pt]) {
        pt--;
    }

    return vis[pt] = true, pt;
}

std::vector<int> perm(int n) {
    for (int i = 0; i < n; i++) {
        vis[i] = false;
    }

    std::vector<int> p(n, -1);

    int l = 0, r = n - 1, mex = n, cur;

    pt = n - 1;

    while (l < r) {
        while (l < r && p[l] < 0 && (cur = query(l + 1, r)) == mex) {
            p[l++] = getValue();
        }

        if (l < r && p[l] < 0) {
            vis[p[l] = cur] = true;
        }

        while (l < r && p[r] < 0 && (cur = query(l, r - 1)) == mex) {
            p[r--] = getValue();
        }

        if (l < r && p[r] < 0) {
            vis[p[r] = cur] = true;
        }

        if (l == r) {
            break;
        }

        if (p[l] < p[r]) {
            mex = p[r--];
        } else {
            mex = p[l++];
        }
    }

    p[l] = 0;

    return p;
}
