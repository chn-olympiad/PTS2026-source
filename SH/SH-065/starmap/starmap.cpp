#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	
    report(std::min(n * (n - 1) / 2, n * (n - 1) / 2 - k * (k - 1) / 2 + m));
    //invert(std::vector<int>{1, 3});
    //invert(std::vector<int>{1, 4});
    //invert(std::vector<int>{2, 4});
    //invert(std::vector<int>{3, 4});
}

