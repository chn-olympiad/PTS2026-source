#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 30010;
int n, pos[N];
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    vector<int> p(n, -1);
    int x = query(1, n - 1), y = query(0, n - 2);
    int l = 0, r = n - 1;
    p[l] = x, p[r] = y;
    while (l + 1 < r && max(x, y) > 1) {
        if (x < y) {
            --r;
            while (l + 1 < r) {
                int u = query(l, --r);
                if (u != y) {
                    p[++r] = y = u; break;
                }
            }
            if (l + 1 == r) p[r] = x == 1 ? 0 : 1;
        } else {
            ++l;
            while (l + 1 < r) {
                int u = query(++l, r);
                if (u != x) {
                    p[--l] = x = u; break;
                }
            }
            if (l + 1 == r) p[l] = y == 1 ? 0 : 1;
        }
    }
//    for (int i=0; i<n; ++i) printf("%d ", p[i]); putchar(10);
    for (int i=0; i<n; ++i) pos[i] = -1;
    for (int i=0; i<n; ++i)
        if (~p[i]) pos[p[i]] = i;
    vector<int> res;
    l = pos[0], r = pos[0];
    for (int i=0,j; i<n; i=j) {
        j = i + 1;
        while (j < n && pos[j] == -1) ++j;
        for (int k=i+1; k<j; ++k) p[res.back()] = k, res.pop_back();
        if (j == n) break;
        if (pos[j] < l) {
            for (int k=l-1; k>pos[j]; --k) res.push_back(k);
            l = pos[j];
        } else {
            for (int k=r+1; k<pos[j]; ++k) res.push_back(k);
            r = pos[j];
        }
    }
    return p;
}
