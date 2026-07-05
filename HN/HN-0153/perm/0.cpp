#include <bits/stdc++.h>
using namespace std;
int a[30005];
int main() {
  freopen("perm3.in", "w", stdout);
  srand(time(0));
  int n = 3e4;
  cout << "11 1\n" << n << "\n";
  iota(a + 1, a + n + 1, 0);
  // reverse(a + 2, a + n + 1);
  // swap(a[n - 1], a[n]);
  random_shuffle(a + 1, a + n + 1);
  sort(a + 1, a + 10000 + 1, greater<int>());
  sort(a + 10000 + 1, a + n + 1);
  for (int i = 1; i <= n; i++) cout << a[i] << " ";
  return 0;
}