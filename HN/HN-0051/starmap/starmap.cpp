#include <algorithm>
#include <cassert>
#include <tuple>
#include <iostream>
#include <vector>
#include "starmap.h"

using namespace std;
using LL = long long;
using PII = pair<int, int>;
constexpr int kN = 500 + 1;

void init(int Tc, int T) {}

bool mp[kN][kN];

bool& Map(int i, int j) { return mp[min(i, j)][max(i, j)]; }
void K3(int n) {
  vector<tuple<int, int, int>> vec;
  for (int i = 1; i <= n; i++) {
    int lst = 0;
    for (int j = 1; j <= n; j++) {
      if (Map(i, j) || i == j)  continue;
      if (lst != 0) {
        vec.push_back({i, j, lst});
        Map(i, j) = Map(i, lst) = 1, Map(j, lst) ^= 1;
        lst = 0;
      } else
        lst = j;
    }
  }
  report(count(mp[1], mp[n + 1], 1));
  sort(vec.begin(), vec.end());
  vec.erase(unique(vec.begin(), vec.end()), vec.end());
  for (auto [i, j, k] : vec)
    invert({i, j, k});
}

void starmap(int n, int m, int k, int p, vector<int> U, vector<int> V) {
  fill(mp[1], mp[n + 1], 0);
  for (int i = 0; i < m; i++)
    mp[U[i]][V[i]] = 1;
  if (k == 3)
    return K3(n);
}