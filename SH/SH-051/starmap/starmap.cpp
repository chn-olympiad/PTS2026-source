#include "starmap.h"
#include<cstdio>
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    report((n*(n-1)>>1)-1+((((k)*(k-1)>>1)&1)?1:(m^1)));
}

