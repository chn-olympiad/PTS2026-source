#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
    return;
}

struct node {
    int v, i;
};

bool Comp(node x, node y) {
    return x.v > y.v;
}

vector <int> perm(int n) {
    vector <int> p(n, -1);
    vector <node> g;
    int i = n - 1, j = 0;
    int u = n, v = n;
    while(i > 0) {
        i--;
        int x = query(0, i);
        if(x < u) {
            p[i + 1] = x;
            u = x;
        }
        else {
            g.push_back({u + 1, i + 1});
        }
        if(x == 0) break;
    }
    while(j < i + 1) {
        j++;
        int x = query(j, n - 1);
        if(x < v) {
            p[j - 1] = x;
            v = x;
        }
        else {
            g.push_back({v + 1, j - 1});
        }
    }
    sort(g.begin(), g.end(), Comp);
    vector <int> f(n, 0);
    int q = n - 1;
    for(int i = 0; i < n; i++) {
        if(p[i] > -1) {
            f[p[i]] = 1;
        }
    }
    for(auto tmp : g) {
        int i = tmp.i;
        while(q >= 0 && f[q] == 1) q--;
        p[i] = q;
        q--;
    }
    return p;
}
