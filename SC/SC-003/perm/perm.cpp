#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

typedef long long lnt;

//const int N = 

int Tid;


void init(int c, int) {
    Tid = c;
    return;
}

vector<int> perm(int n) {
    vector<int> a(n, 0);
    vector<int> b(n, 0);
    vector<vector<int>> q(n);
    int x = 0, la = 1e9;
    while (x < n) {
        if (x == n - 1) {
            a[x] = 0;
            break;
        }
        a[x] = query(x + 1, n - 1);
        if (!a[x]) {
            break;
        }
        if (a[x] == la) {
            q[a[x]].emplace_back(x);
        }
        la = a[x];
        ++ x;
    }
    la = 1e9;
    for (int y = n - 1; y > x; -- y) {
        a[y] = query(0, y - 1);
        if (a[y] == la) {
            q[a[y]].emplace_back(y);
        }
        la = a[y];
    }
    for (int i : a) {
        b[i] = 1;
    }
    vector<int> Q;
    for (int i = n - 1; i >= 0; -- i) {
        if (!b[i]) {
            Q.emplace_back(i);
        }
        for (auto y : q[i]) {
            a[y] = Q.back();
            Q.pop_back();
        }
    }
    return a;
}