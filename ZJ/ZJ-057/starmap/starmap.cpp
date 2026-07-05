#include <bits/stdc++.h>
#include "starmap.h"

void init(int, int) { }
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{ int M{n * (n - 1) >> 1}, c{m + (((M - m) >> 2) << 2)}; if (c == M - 3) { c = M - 1; } if (c == M - 2) { c = M; } report(c); }
