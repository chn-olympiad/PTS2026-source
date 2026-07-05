#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    int c = n * (n - 1) / 2 - m % k;
    report(c);
}
