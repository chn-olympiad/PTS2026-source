#include "perm.h"
#include <bits/stdc++.h>
#define For(i, x, y) for (int i = (x); i <= (y); i++)
#define rep(i, x, y) for (int i = (x); i >= (y); i--)
using namespace std;

void init(int c, int t) {
    return;
}

map<pair<int, int>, int> res;

int m;

int get(int l, int r) {
    if (!l && r == m - 1) return m;
    if (res.count(make_pair(l, r))) return res[make_pair(l, r)];
    return res[make_pair(l, r)] = query(l, r);
}

const int N = 3e4 + 5;
int inv[N];
bool flag[N];
std::vector<int> perm(int n) {
    m = n;
    res.clear();
    int p = 0;
    rep (i, n - 2, 0) {
        int v = get(0, i);
        if (!v) {
            p = i + 1;
            break;
        }
    }
    For (i, 0, n - 1) inv[i] = -1, flag[i] = 0;
    inv[0] = p;
    flag[p] = 1;
    int lst = get(0, p);
    For (i, p + 1, n - 1) {
        int v = get(0, i);
        if (lst != v) {
            inv[lst] = i;
            lst = v;
            flag[i] = 1;
        }
    } 
    lst = get(p, n - 1);
    rep (i, p - 1, 0) {
        int v = get(i, n - 1);
        if (lst != v) {
            inv[lst] = i;
            lst = v;
            flag[i] = 1;
        }
    }
    int l = p, r = p;
    queue<int> qu;
    For (i, 1, n - 1) {
        if (inv[i] != -1) {
            if (inv[i] < l) {
                For (j, inv[i] + 1, l - 1) {
                    qu.push(j);
                }
                l = inv[i];
            } else {
                assert(inv[i] > r);
                For (j, r + 1, inv[i] - 1) {
                    qu.push(j);
                }
                r = inv[i];
            }
        }
    }
    assert(!l && r == n - 1);
    For (i, 0, n - 1) {
        if (inv[i] == -1) {
            inv[i] = qu.front(); qu.pop();
        }
    }
    vector<int> ans(n);
    For (i, 0, n - 1) ans[inv[i]] = i;
    return ans;
}
