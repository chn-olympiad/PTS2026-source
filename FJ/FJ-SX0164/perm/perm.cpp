#include <bits/stdc++.h>
#include "perm.h"
const int N = 3e4 + 5;
using namespace std;
int a[N], pos[N], nxt[N];
void init(int c, int t) {
    return;
}
int find(int x) {
    if(nxt[x] != x) nxt[x] = find(nxt[x]);
    return nxt[x];
}
vector<int> perm(int n) {
    vector<int> b;
    for (int i = 0; i < n; i++) a[i] = pos[i] = -1, nxt[i] = i;
    int L = 0, lst = n;
    while(L + 1 < n) {
        int x = query(L + 1, n - 1);
        if(x >= lst) { L ++; continue; }
        a[L] = x, pos[x] = L, nxt[L] = L + 1, lst = x;
        if(x == 0) break;
        L ++;
    }
    if(pos[0] == -1) L = pos[0] = n - 1, a[n - 1] = 0;
    int R = n - 1; lst = n;
    while(R > L) {
        int x = query(0, R - 1);
        if(x >= lst) { R --; continue; }
        a[R] = x, pos[x] = R, nxt[R] = R + 1, lst = x;
        R --;
    }
    int l = pos[0], r = pos[0];
    for (int i = 1; i < n; i++) {
        if(pos[i] == -1) {
            int x = find(nxt[l]);
            a[x] = i, nxt[x] = x + 1;
        } else {
            l = min(l, pos[i]);
            r = max(r, pos[i]);
        }
    }
    for (int i = 0; i < n; i++) b.push_back(a[i]);
    return b;
}
