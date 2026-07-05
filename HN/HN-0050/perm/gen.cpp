#include <random>
#include <chrono>
#include <iostream>
#include <algorithm>

using namespace std;

mt19937 rnd(chrono::steady_clock().now().time_since_epoch().count());

int t = 10, n = 100, p[100000];

int main() {
  freopen("perm.in", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  for (cout << 0 << ' ' << t << '\n'; t--; ) {
    cout << n << '\n';
    for (int i = 0; i < n; ++i) {
      p[i] = i;
    }
    shuffle(p, p + n, rnd);
    for (int i = 0; i < n; ++i) {
      cout << p[i] << ' ';
    }
    cout << '\n';
  }
  return 0;
}