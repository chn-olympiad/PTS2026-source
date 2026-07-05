#include <bits/stdc++.h>
#include "perm.h"
#define int long long
using namespace std;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vector<int> ret(n, -1), flg(n, 0);
    int s = 0, lst = -1;
    for (int i = 0;i < n;i++) {
        int u = query(i + 1, n - 1);
        if (u != lst) ret[i] = u, flg[u] = 1;
        lst = u;
        if (u == 0) { s = i; break; }
    }
    lst = -1;
    for (int i = n - 1;i > s;i--) {
        int u = query(0, i - 1);
        if (u != lst) ret[i] = u, flg[u] = 1;
        lst = u;
    }
    int l = 0, r = n - 1, pos = n - 1;
    while (l <= r) {
        while (ret[l] != -1 && l < n) l++;
        while (ret[r] != -1 && r >= 0) r--;
        while (flg[pos] && pos >= 0) pos--;
        if (pos < 0) break;
        int u = ret[l - 1], v = ret[r + 1];
        if (u > v) ret[l] = pos;
        else ret[r] = pos;
        flg[pos] = 1;
    }
    return ret;
}
