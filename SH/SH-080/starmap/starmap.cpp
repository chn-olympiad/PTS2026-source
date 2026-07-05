#include "starmap.h"
#include<bits/stdc++.h>
#define pb emplace_back
using namespace std;

int n, m, k, p;

void init(int c, int t) {
    return;
}

void starmap(int a, int b, int c, int d, vector<int> v1, vector<int> v2) {
    n = a, m = b, k = c, p = d;
    for(int i = 0; i < m; ++i) {
        int u = v1[i], v = v2[i];
        e[u].pb(v);
        e[v].pb(u);
    }
    report(n*(n - 1)/2);
    for(int i = 1; i <= p; ++i)
}