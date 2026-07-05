#include "starmap.h"
//it's not always the way back what starmap gives.
//but it's inhuman to pass the starmap.
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    int g=n*(n-1);
    g/=2;
    g-=m;
    int alline=g/k;
    int ans=alline*k+m;
    report(ans);
}
