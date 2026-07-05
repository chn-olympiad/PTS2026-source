#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define debug(...) fprintf(stderr, __VA_ARGS__)

// int query(int l, int r);

void init(int c, int t) {
    ;
}

const int M = 30005;
int n;
int rec[2][M];

int Q(int l, int r) {
    if (l == 0 && r == n - 1) return n;
    if (l == 0) if (rec[0][r] != -1) return rec[0][r]; else return rec[0][r] = query(l, r);
    else if (rec[1][l] != -1) return rec[1][l]; else return rec[1][l] = query(l, r);
}

std::vector<int> perm(int n) {
    ::n = n;
    memset(rec, -1, sizeof(rec));
    int pos0 = -1;
    {
        for (int i = n - 1; i >= 0; i--) {
            if (Q(0, i) == 0) {
                pos0 = i + 1;
                break;
            }
        }
    }
    assert(pos0 != -1);
    int cur = 1;
    int l = pos0, r = pos0;
    vector<int> ans(n);
    ans[pos0] = 0;
    queue<int> poq;
    while (cur < n) {
        // bool F = false;
        // if (cur == 1896) F = true;
        if (Q(0, r) == cur) {
            // right
            int L = r + 1, R = n - 1;
            // find the first p that Q(0, p) > cur, p in [L, R]
            while (L <= R) {
                int mid = (L + R) >> 1;
                if (Q(0, mid) == cur) L = mid + 1;
                else R = mid - 1;
            }
            ans[L] = cur;
            for (int i = r + 1; i < L; i++) poq.push(i);
            r = L;
            int v = Q(0, L);
            if (v == cur + 1) {
                cur++;
                continue;
            }
            bool fl = true;
            for (int i = cur + 1; i < min(v, n); i++) {
                if (Q(l, n - 1) == i) {
                    // set cur here
                    cur = i;
                    fl = false;
                    break;
                }
                int p = poq.front();
                poq.pop();
                ans[p] = i;
            }
            if (fl) cur = v;
        }
        else {
            // left
            int L = 0, R = l - 1;
            // find the last p that Q(p, n - 1) > cur, p in [L, R]
            while (L <= R) {
                int mid = (L + R) >> 1;
                if (Q(mid, n - 1) == cur) R = mid - 1;
                else L = mid + 1;
            }
            ans[R] = cur;
            for (int i = R + 1; i < l; i++) poq.push(i);
            l = R;
            int v = Q(R, n - 1);
            if (v == cur + 1) {
                cur++;
                continue;
            }
            bool fl = true;
            for (int i = cur + 1; i < min(v, n); i++) {
                if (Q(0, r) == i) {
                    cur = i;
                    fl = false;
                    break;
                }
                int p = poq.front();
                poq.pop();
                ans[p] = i;
            }
            if (fl) cur = v;
        }
    }
    // debug("returned.\n");
    return ans;
}