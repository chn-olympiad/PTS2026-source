#include <iostream>
#include <random>
#include <chrono>

using namespace std;

mt19937 rnd(chrono::steady_clock().now().time_since_epoch().count());

int tt = 5, n = 5000;

int main() {
  freopen("recollector.in", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  for (cout << 0 << ' ' << tt << '\n'; tt--; ) {
    cout << n << '\n';
    for (int i = 2; i <= n; ++i) {
      cout << uniform_int_distribution<int>(max(1, i - 1), i - 1)(rnd) << ' ' << i << '\n';
    }
  }
  return 0;
}