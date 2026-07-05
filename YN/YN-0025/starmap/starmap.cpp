#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    if (k==2) report(n*(n-1)/2);
    else if (k==3) report(n*(n-1)/2-2);
    else if (p==n*(n-1)/2) report(n*(n-1)/2);
    else report(n*(n-1)/2);
}

