#include <iostream>
#include <vector> 
#include <deque>

using namespace std;

void file () {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
}

int cid;

namespace solveA {
  const int kN = 255;

  int n, m;
  int a[kN], b[kN];
  vector<int> ops;
  deque<int> q; 
  bool fl;

  void dfs () {
    if (fl) return; 
    if (q.size() == m) {
      bool f = 1; 
      for (int i = 0; i < m; ++i) {
        f &= q[i] == b[i + 1];
      }
      if (f) {
        fl = 1;
        cout << "Yes" << '\n';
        for (auto i : ops) {
          cout << i << ' ';
        }
        cout << '\n';
      }
      return;
    }
    int a = q[0], b = q[1];
    q.pop_front(), q.pop_front();
    q.push_back(a ^ b);
    ops.push_back(1);
    dfs();
    if (fl) return;
    ops.pop_back(); 
    q.pop_back();
    q.push_front(b), q.push_front(a);
    b = q.back();
    q.pop_back();
    a = q.back();
    q.pop_back();
    q.push_front(a ^ b);
    ops.push_back(2);
    dfs();
    q.pop_front();
    q.push_back(a), q.push_back(b);
    ops.pop_back();
  }

  void main () {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
      cin >> a[i];
    }
    for (int i = 1; i <= m; ++i) {
      cin >> b[i];
    }
    ops.clear();
    q.clear();
    for (int i = 1; i <= n; ++i) {
      q.push_back(a[i]);
    }
    fl = 0;
    dfs();
    if (!fl) {
      cout << "No" << '\n';
    }
  }
}

namespace solveB {
  const int kN = 255 + 5;
  int n, m;
  int a[kN], b[kN];

  void main () {
    cin >> n >> m;
    int sum = 0; 
    for (int i = 1; i <= n; ++i) {
      cin >> a[i];
      sum ^= a[i];
    }
    for (int i = 1; i <= m; ++i) {
      cin >> b[i];
    }
    if (sum == b[1]) {
      cout << "Yes" << '\n';
      int t = n - m;
      while (t--) cout << 1 << ' ';
      cout << '\n';
    }
    else {
      cout << "No" << '\n';
    }
  }
}

void fakemain () {
  if (cid <= 2) return solveA::main(), void();
  if (cid <= 3) return solveB::main(), void();
}

int main () {
  file();
  cin.tie(0)->sync_with_stdio(0);
  int t;
  cin >> cid >> t;
  while (t--) fakemain();
  return 0; 
}