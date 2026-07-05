#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

using i64 = long long;

void init(int c, int t) {
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	i64 ans = 1ll * n * (n - 1) / 2;
	report(ans);
	invert(std::vector<int>{1, 3});
}
