#include <bits/stdc++.h>
#include <unistd.h>
#define rand(l, r) (rnd() % ((r) - (l) + 1) + l)

using namespace std;
using ll = long long;

const ll W = ll(1.6e9);

mt19937_64 rnd(time(0));

int main() {
  cout << rand(1, W) << ' ' << rand(1, W);
  return 0;
}