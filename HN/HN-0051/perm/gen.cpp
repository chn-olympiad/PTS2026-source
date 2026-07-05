#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
#include <random>
#include <chrono>

using namespace std;
using LL = long long;
using PII = pair<int, int>;
mt19937 Rand(chrono::steady_clock().now().time_since_epoch().count());

int main() {
  freopen("perm.in", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  int n = 3000;
  cout << "0 100\n";
  for (int T = 100; T--;) {
    cout << n << '\n';
    vector<int> a(n);
    iota(a.begin(), a.end(), 0);
    shuffle(a.begin(), a.end(), Rand);
    for (auto w : a)
      cout << w << ' ';
    cout << '\n';
  }
  return 0;
}