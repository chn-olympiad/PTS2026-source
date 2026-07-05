#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

void init(int c, int t) {}

vector<int> perm(int n) {
  vector<int> res(n, -1), val(n, 0), vis(n, 0);
  vector<int> not_now;
  for (int i = 0, lst = -1; i < n - 1; ++i) {
    int v = query(i + 1, n - 1);
    if (v != lst) {
      vis[v] = true;
      res[i] = v, lst = v;
    } else {
      val[i] = v;
    }
    if (v == 0) break;
  }

  for (int i = n - 1, lst = -1; i > 0; --i) {
    if (res[i] == 0) break;
    int v = query(0, i - 1);
    if (v != lst) {
      vis[v] = true;
      res[i] = v, lst = v;
    } else {
      val[i] = max(val[i], v);
    }
  }

  for (int i = 0; i < n; ++i) {
    if (res[i] == -1) {
      not_now.push_back(i);
    }
  }

  sort(not_now.begin(), not_now.end(), [&](int x, int y) {
    return val[x] < val[y];
  });

  for (int i = n - 1, cnt = static_cast<int>(not_now.size()); i >= 0; --i) {
    if (!vis[i]) res[not_now[--cnt]] = i;
  }
  return res;
}

// int main() {
//   assert(freopen("perm.in", "r", stdin));
//   assert(freopen("perm.out", "w", stdout));
//   int a, b;
//   cin >> a >> b;
//   cout << a + b << '\n';
//   return 0;
// }
