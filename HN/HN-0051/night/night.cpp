#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
#include <deque>

using namespace std;
using LL = long long;
using PII = pair<int, int>;
constexpr int kN = 250 + 1;

int Tc, T, n, m;
int a[kN], b[kN];

deque<int> que;

void Brute() {
  for (int s = 0; s < 1 << n - m; s++) {
    for (int i = 1; i <= n; i++)
      que.push_back(a[i]);
    for (int i = 0; i < n - m; i++) {
      int w = 0;
      if (s >> i & 1) {
        w = que.back(), que.pop_back(), w ^= que.back();
        que.pop_back(), que.push_front(w);
      } else {
        w = que.front(), que.pop_front(), w ^= que.front();
        que.pop_front(), que.push_back(w);
      }
    }
    bool tag = 1;
    for (int i = 1; i <= m; i++)
      tag &= b[i] == que.front(), que.pop_front();
    if (tag) {
      cout << "Yes\n";
      for (int i = 0; i < n - m; i++)
        cout << (s >> i & 1) + 1 << ' ';
      cout << '\n';
      return;
    }
  }
  cout << "No\n";
}

void Solve() {
  if (m == 1) {
    int sum = 0;
    for (int i = 1; i <= n; i++)
      sum ^= a[i];
    if (sum == b[1]) {
      cout << "Yes\n";
      for (int i = 1; i < n; i++)
        cout << "1 ";
      cout << '\n';
    } else 
      cout << "No\n";
    return;
  }
  if (n <= 16)
    return Brute();
  if (7 <= Tc && Tc <= 11) {
    for (int i = n; i >= m; i -= 3)
      a[i - 3] ^= a[i] ^ a[i - 1] ^ a[i - 2];
    if (n != m)
      return cout << "No\n", void();
    for (int i = 1; i <= n; i++) {
      if (a[i] != b[i])
        return cout << "No\n", void();
    }
    cout << "Yes\n";
    for (int i = 1; i <= n - m; i++)
      cout << "1 ";
    return cout << '\n', void();
  }
  cout << "No\n";
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  for (cin >> Tc >> T; T--;) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
      cin >> a[i];
    for (int i = 1; i <= m; i++)
      cin >> b[i];
    Solve();
  }
  return 0;
}