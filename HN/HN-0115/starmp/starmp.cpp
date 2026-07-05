#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    report(n * (n - 1) / 2);
    std::vector<int> now;
    for(int i = 1; i <= k; i++){
      now.push_back(i);
    }
    for(int i = 1; i <= p; i++){
      invert(now);
    }
}
