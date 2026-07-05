#include <bits/stdc++.h>

using namespace std;

mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());

vector<int> v;

int main() {
  freopen("perm.in", "w", stdout);
  cin.tie(0)->ios::sync_with_stdio(0);
  cout << "0 100\n";
  for (int i = 1; i <= 100; i++) {
    cout << "100\n";
    for (int i = 0; i < 100; i++) {
      v.push_back(i);
    }
    shuffle(v.begin(), v.end(), rnd);
    shuffle(v.begin(), v.end(), rnd);
    shuffle(v.begin(), v.end(), rnd);
    shuffle(v.begin(), v.end(), rnd);
    shuffle(v.begin(), v.end(), rnd);
    shuffle(v.begin(), v.end(), rnd);
    for (int i : v) {
      cout << i << ' ';
    }
    cout << '\n';
    v.clear();
  }
  return 0;
}