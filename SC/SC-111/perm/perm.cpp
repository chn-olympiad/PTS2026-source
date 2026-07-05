#include "perm.h"
#include <vector>

void init(int c, int t) {
    return;
}

int getMex(int l, int r) {
    return ((l == r) ? 0 : query(l, r - 1));
}

std::vector<int> perm(int n) {
    std::vector<int> p(n, -1);
    int last = -1, pos = -1;
    for (int i = n - 1; ~i; i --) {
        int tmp = getMex(0, i);
        if (tmp ^ last) {
            p[i] = tmp, last = tmp;
        }
        if (!tmp) {
            pos = i;
            break;
        }
    }
    last = -1;
    for (int i = 0; i < pos; i ++) {
        int tmp = getMex(i + 1, n);
        if (tmp ^ last) {
            p[i] = tmp, last = tmp;
        }
    }
    std::vector<int> inv_p(n, -1), V;
    for (int i = 0; i < n; i ++) {
        if (~p[i]) {
            inv_p[p[i]] = i;
        }
    }
    int L = pos, R = pos + 1;
    for (int i = 1; i < n; i ++) {
        if (!~inv_p[i]) {
            p[V.back()] = i, V.pop_back();
        } else {
            int tmp = inv_p[i];
            if (tmp < L) {
                while (L > tmp) {
                    L --;
                    if (!~p[L]) {
                        V.push_back(L);
                    }
                }
            }
            if (tmp >= R) {
                while (R <= tmp) {
                    if (!~p[R]) {
                        V.push_back(R);
                    }
                    R ++;
                }
            }
        }
    }
    return p;
}