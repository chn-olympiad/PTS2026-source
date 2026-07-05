#include <iostream>
#include <algorithm>
#include <random>
#include <ctime>
using namespace std;
using ll = long long;
mt19937 rnd (time (0));
int n = 300;
int a[30010], t = 10;
struct Rnd {
  ll operator () (ll x) {
    return rnd () % x;
  }
};
int main () {
  cin.tie (0)->sync_with_stdio (false);
  freopen ("perm.in", "w", stdout);
  cout << 0 << ' ' << 10 << '\n';
  for (int i = 0; i < n; i++) {
    a[i] = i;
  }
  while (t--) {
    cout << n << '\n';
    random_shuffle (a, a + n, Rnd ());
    for (int i = 0; i < n ; i++) cout << a[i] << ' ';
    cout << '\n';
  }
  return 0;
}

