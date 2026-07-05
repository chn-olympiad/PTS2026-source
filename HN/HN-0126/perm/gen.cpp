#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ull = unsigned long long;

const int N = 1000;

int T = 100, n, a[N];
mt19937_64 rnd(time(0));

ll rand(ll l, ll r) {
  return ll(rnd() % (r - l + 1)) + l;
}

int main() {
  cout << "0 " << T << '\n';
  while (T--) {
    cout << (n = rand(1, N)) << '\n';
    for (int i = 0; i < n; i++) a[i] = i;
    random_shuffle(a, a + n);
    for (int i = 0; i < n; i++) cout << a[i] << ' ';
    cout << '\n';
  }
  return 0;
}