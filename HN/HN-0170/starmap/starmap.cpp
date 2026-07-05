#include <iostream>
#include <algorithm>
#include <bits/stdc++.h>
#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    int maxx = 0;
    vector<int>ve;
    ve.clear();
    for(int i = 0;i < (1 << n);i ++)
    {
        if(__builtin_popcount(i) != k)continue ;
        ve.push_back(i);
    }
    report(n * (n - 1) / 2);
}
