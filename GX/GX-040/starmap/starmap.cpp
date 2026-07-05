#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    report(n-1);
    for(int i=1;i<=n-1;i++)
    {
         invert(std::vector<int>{i, i+1});
    }
}
