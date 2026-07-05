#include <bits/stdc++.h>

using namespace std;

namespace Farewell {

constexpr int N = 250 + 5;

int c, T, n, a[N], m, b[N];

namespace BF {

int seq[N];
std::deque<int> dq;

bool dfs(int now) {
  if (now > n - m) return std::equal(dq.begin(), dq.end(), b + 1);
  seq[now] = 1;
  auto x = dq.front();
  dq.pop_front();
  auto y = dq.front();
  dq.pop_front();
  dq.push_back(x ^ y);
  if (dfs(now + 1)) return true;
  dq.pop_back();
  dq.push_front(y);
  dq.push_front(x);
  seq[now] = 2;
  x = dq.back();
  dq.pop_back();
  y = dq.back();
  dq.pop_back();
  dq.push_front(x ^ y);
  if (dfs(now + 1)) return true;
  dq.pop_front();
  dq.push_back(x);
  dq.push_back(x);
}

void solve() {
  dq.clear();
  for (int i = 1; i <= n; ++i) dq.push_back(a[i]);
  if (dfs(1)) {
    cout << "Yes\n";
    for (int i = 1; i <= n - m; ++i) cout << seq[i] << ' ';
  } else
    cout << "No";
}

}

int my_main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);

  cin.tie(nullptr);
  cin.sync_with_stdio(false);
  cin >> c >> T;
  for (int t = 1; t <= T; ++t, cout << '\n') {
    cin >> n >> m;
    int xr = 0;
    for (int i = 1; i <= n; ++i) {
      cin >> a[i];
      xr ^= a[i];
    }
    for (int i = 1; i <= m; ++i) {
      cin >> b[i];
      xr ^= b[i];
    }
    if (xr) {
      cout << "No";
      continue;
    }
    if (std::equal(a + 1, a + n + 1, b + 1, b + m + 1)) {
      cout << "Yes\n";
      continue;
    }
    if (m == 1) {
      cout << "Yes\n";
      for (int i = 1; i <= n - m; ++i) cout << "1 ";
      continue;
    }
    BF::solve();
  }

  return 0;
}

}  // namespace Farewell.

int main() { return Farewell::my_main(); }
