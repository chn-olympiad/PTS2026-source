#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N = 3e4 + 5;
set<int> s;
vector<int> ans;
int a[N], lst, qry, op;

void init(int c, int t) {
    return;
}

void ins(int l, int r) {
    if (l > r) {
        return;
    }
    for (int i = l; i <= r; i++) {
        s.insert(i);
    }
}

std::vector<int> perm(int n) {
    s.clear();
    ans.clear();
    for (int i = 0; i < n; i++) {
        a[i] = -1;
    }
    int l = 0, r = n - 1, res = -1;
    if (query(0, 0) > 0) {
        r = -1, res = 0;
    }
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (query(0, mid) != 0) {
            res = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    int cl = res, cr = res;
    a[cl] = 0;
    lst = 1;
    qry = -1;
    if (res < n / 2) {
        op = 0;
    } else {
        op = 1;
    }
    for (int i = 1; i < n - 1; i++) {
        if (lst > i) {
            a[*s.begin()] = i;
            s.erase(s.begin());
            continue;
        }
        bool ok = 0;
        if (qry > i) {
            ok = 1;
        } else {
            if (op == 0) {
                qry = query(cl, n - 1);
            } else {
                qry = query(0, cr);
            }
            if (qry > i) {
                ok = 1;
            }
        }
        if ((op == 0 && ok == 0) || (op == 1 && ok == 1)) {
            for (int j = cl - 1; j >= 0; j--) {
                int cur = query(j, cr);
                if (cur > i) {
                    ins(j + 1, cl - 1);
                    cl = j;
                    a[cl] = i;
                    lst = cur;
                    break;
                }
            }
        } else {
            for (int j = cr + 1; j < n; j++) {
                int cur = query(cl, j);
                if (cur > i) {
                    ins(cr + 1, j - 1);
                    cr = j;
                    a[cr] = i;
                    lst = cur;
                    break;
                }
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (a[i] == -1) {
            a[i] = n - 1;
        }
        ans.push_back(a[i]);
    }
    return ans;
}
