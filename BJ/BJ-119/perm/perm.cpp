#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}

std::map<std::pair<int, int>, int> s;

int Q(int l, int r) {
    std::pair<int, int> u = std::make_pair(l, r);
    if (s.find(u) != s.end())
        return s[u];
    return s[u] = query(l - 1, r - 1);
}

int L[30005];
int R[30005];
int L_mn;
int R_mx;

int find0(int n) {
    int l = 1, r = n, res = -1;
    while (l <= r) {
        int mid = (l + r) >> 1;
        int mex = Q(1, mid);
        for (int i = 0; i < mex; i++)
            R[i] = std::min(R[i], mid);
        L[mex] = mid + 1;
        if (mex > 0) {
            r = mid - 1;
            res = mid;
        } else
            l = mid + 1;
    }
    L_mn = R_mx = res;
    return res;
}

int lst;

int find(int x, int n) {
    if (lst > x)
        return -1;
    int mex = Q(1, R_mx), l, r, res = 0;
    for (int i = x; i < mex; i++)
        R[i] = std::min(R[i], R_mx);
    if (mex > x) {
        l = L[x], r = std::min(L_mn - 1, R[x]);
        while (l <= r) {
            int mid = (l + r) >> 1;
            int mex = Q(mid, R_mx);
            for (int i = x; i < mex; i++) {
                L[i] = std::max(L[i], mid);
                R[i] = std::min(R[i], R_mx);
            }
            if (mex > x) {
                l = mid + 1;
                res = mid;
                lst = mex;
            } else
                r = mid - 1;
        }
    } else {
        l = std::max(R_mx + 1, L[x]), r = R[x];
        while (l <= r) {
            int mid = (l + r) >> 1;
            int mex = Q(L_mn, mid);
            for (int i = x; i < mex; i++) {
                L[i] = std::max(L[i], L_mn);
                R[i] = std::min(R[i], mid);
            }
            if (mex > x) {
                r = mid - 1;
                res = mid;
                lst = mex;
            } else
                l = mid + 1;
        }
    }
    L_mn = std::min(L_mn, res);
    R_mx = std::max(R_mx, res);
    return res;
}

int ANS[30005];

std::vector<int> perm(int n) {
    lst = 0;
    s.clear();
    for (int i = 0; i < n; i++)
        L[i] = 1, R[i] = n;

    memset(ANS, -1, sizeof(ANS));
    ANS[find0(n)] = 0;

    for (int i = 1; i < n; i++) {
        int res = find(i, n);
        if (~res)
            ANS[res] = i;
        else {
            for (int j = L_mn + 1; j < R_mx; j++)
                if (!~ANS[j]) {
                    ANS[j] = i;
                    break;
                }
        }
    }
    std::vector<int> ans;
    for (int i = 1; i <= n; i++)
        ans.push_back(ANS[i]);
    return ans;
}
