#include <bits/stdc++.h>

using namespace std;
using ll = long long;

void FileIO (string s) {
  freopen((s + ".in").c_str(), "r", stdin);
  freopen((s + ".out").c_str(), "w", stdout);
}

int TestID, T, n, m, stk[255], top, flag, ans[255];
deque<int> a, b;

void dfs (deque<int> x) {
  if (flag) return ;
  if (x.size() == m) {
    if (x == b) {
      flag = 1;
      for (int i = 1; i <= n - m; i++) ans[i] = stk[i];
    }
    return ;
  }
  int c = x[0], d = x[1];
  x.pop_front(), x.pop_front(), x.push_back(c ^ d), stk[++top] = 1, dfs(x), x.pop_back(), x.push_front(d), x.push_front(c), top--;
  c = *prev(x.end()), d = *prev(prev(x.end()));
  x.pop_back(), x.pop_back(), x.push_front(c ^ d), stk[++top] = 2, dfs(x), x.pop_front(), x.push_back(d), x.push_back(c), top--;
}

void Solve () {
  cin >> n >> m, flag = 0, a = b = deque<int> ();
  if (TestID == 3) {
    int now = 0, x;
    for (int i = 1; i <= n; i++)
      cin >> x, now ^= x;
    cin >> x;
    if (now == x) {
      cout << "Yes\n";
      for (int i = 1; i <= n - 1; i++) cout << 1 << ' ';
    } else cout << "No";
    return ;
  }
  for (int i = 1, x; i <= n; i++) cin >> x, a.push_back(x);
  for (int i = 1, x; i <= m; i++) cin >> x, b.push_back(x);
  dfs(a);
  if (flag) {
    cout << "Yes\n";
    for (int i = 1; i <= n - m; i++) cout << ans[i] << ' ';
  } else cout << "No";
}

signed main () {
  ios::sync_with_stdio(0), cin.tie(0);
  FileIO("night");
  for (cin >> TestID >> T; T--; Solve(), cout << '\n') {}
  return 0;
}
