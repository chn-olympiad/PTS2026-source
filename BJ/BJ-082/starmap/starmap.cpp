#include "starmap.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    report(std::min((n*(n-1)/2-m)/(k*(k-1)/2),p)*(k*(k-1)/2)+m);
    return;
}
