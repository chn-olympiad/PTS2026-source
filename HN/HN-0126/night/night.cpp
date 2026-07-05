#include <bits/stdc++.h>

using namespace std;

const int MAXN = 255;

int subtask, T, n, m, a[MAXN], b[MAXN], out[MAXN];

namespace Solution1 {
  deque<int> dq;
  bool flag = 0;

  void dfs(int x) {
    if (flag) return ;
    if (dq.size() == m) {
      for (int i = 0; i < m; i++) {
        if (dq[i] != b[i + 1]) return ;
      }
      flag = 1, cout << "Yes\n";
      for (int i = 0; i < n - m; i++) {
        cout << out[i] << ' ';
      }
      cout << '\n';
      return ;
    }
    int head1 = dq[0], head2 = dq[1];
    int tail1 = dq.back(), tail2 = dq[dq.size() - 2];
    out[x] = 1, dq.pop_front(), dq.pop_front(), dq.push_back(head1 ^ head2);
    dfs(x + 1), dq.pop_back(), dq.push_front(head2), dq.push_front(head1);

    out[x] = 2, dq.pop_back(), dq.pop_back(), dq.push_front(tail1 ^ tail2);
    dfs(x + 1), dq.pop_front(), dq.push_back(tail2), dq.push_back(tail1);
  }

  void solve() {
    dq.clear(), flag = 0;
    for (int i = 1; i <= n; i++) dq.push_back(a[i]);
    dfs(0);
    if (!flag) {
      cout << "No\n";
    }
  }
}

namespace Solution2 {
  void solve() {
    for (int i = 1; i < m; i++) {
      if (a[i] != b[i]) {
        cout << "No\n"; return ;
      }
    }
    int xors = b[m];
    for (int i = m; i <= n; i++) {
      xors ^= a[i];
    }
    if (xors || (n - m) % 3 != 0) {
      cout << "No\n"; return ;
    }
    cout << "Yes\n";
    for (int t = (n - m) / 3; t--; ) {
      cout << "2 2 1 ";
    }
    cout << '\n';
  }
}

void Solve() {
  cin >> n >> m;
  int xors = 0;
  for (int i = 1; i <= n; i++) cin >> a[i], xors ^= a[i];
  for (int i = 1; i <= m; i++) cin >> b[i], xors ^= b[i];
  if (xors) {
    cout << "No\n";
  } else if (subtask <= 2 ) {
    Solution1::solve();
  } else if (subtask  <= 11 && subtask >= 7) {
    Solution2::solve();
  } else if (subtask == 3) {
    cout << "Yes\n";
    for (int i = 0; i < n - m; i++) cout << "1 ";
    cout << '\n';
  } else {
    cout << "No\n";
  }
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  for (cin >> subtask >> T; T--; ) {
    Solve();
  }
  return 0;
}