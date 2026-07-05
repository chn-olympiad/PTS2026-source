#include "starmap.h"
#define loop(a,b)  for (int a = 1 ; a <= b ; ++a)

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int x=1;
    loop(i,n-1) x*=i;
    report(x);
}
