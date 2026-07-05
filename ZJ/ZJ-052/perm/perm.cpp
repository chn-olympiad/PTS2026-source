#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t) {
}

int find0(int l, int r) {
    if (l == r) return l;
    int mid = l + (r - l) / 2;
    if (query(l, mid) > 0) return find0(l, mid);
    else return find0(mid + 1, r);
}

int findl(int l, int r, int r0, int x) {
    if (l == r) return l;
    int mid = l + (r - l) / 2;
    if (query(mid + 1, r0) > x) return findl(mid + 1, r, r0, x);
    else return findl(l, mid, r0, x);
}

int findr(int l, int r, int l0, int x) {
    if (l == r) return l;
    int mid = l + (r - l) / 2;
    if (query(l0, mid) > x) return findr(l, mid, l0, x);
    else return findr(mid + 1, r, l0, x);
}

const int N = 3e4 + 5;
int fa[N];

int fat(int x) {
    if (fa[x] == x) return x;
    return fa[x] = fat(fa[x]);
}

std::vector<int> perm(int n) {
    int x = find0(0, n - 1);
    std::vector<int> vec(n);
    vec[x] = 0;
    // printf("%d\n", x);
    for (int i = 0; i < n; ++i) fa[i] = i;
    fa[x] = x + 1;

    int l = x, r = x;
    for (int i = 1; i < n; ++i) {
        bool b1 = query(0, r) > i, b2 = query(l, n - 1) > i;
        // printf("%d %d %d %d %d\n", i, l, r, b1, b2);
        int z;
        if (b1 && b2) {
            z = fat(l);
        } else if (b1) {
            l = z = findl(0, l - 1, r, i);
        } else {
            r = z = findr(r + 1, n - 1, l, i);
        }
        vec[z] = i;
        fa[z] = z + 1;
    }
    // for (int i = 0; i < n; ++i) {
    //     printf("%d ", vec[i]);
    // }
    // putchar('\n');

    return vec;
}

