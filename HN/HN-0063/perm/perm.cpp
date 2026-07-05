#include "perm.h"
#include <bits/stdc++.h>

namespace AmaoFox {
const int N = 30005;

std::vector<int> perm(int n) {
  std::vector<int> a(n, 0), b(n, 0);
  std::set<int> st;
  for (int i = 1; i < n; i++) {
    a[i - 1] = query(i, n - 1);
    st.insert(a[i - 1]);
    if (!a[i - 1]) {
      break;
    }
  }
  for (int i = n - 2; ~i; i--) {
    if (a[i]) {
      break;
    }
    b[i + 1] = query(0, i);
    st.insert(b[i + 1]);
    if (!b[i + 1]) {
      break;
    }
  }
  std::vector<int> c = a, d = b;
  for (int i = n - 1; i; i--) {
    if (a[i] && a[i] == a[i - 1]) {
      a[i] = n;
    }
  }
  for (int i = 0; i < n - 1; i++) {
    if (b[i] && b[i] == b[i + 1]) {
      b[i] = n;
    }
  }
  std::vector<int> ans(n, -1);
  st.erase(0);
  for (int z = 0; z < n; z++) {
    if (!a[z] && !b[z]) {
      ans[z] = 0;
      int v = 1, x = z - 1, y = z + 1;
      while (v < n) {
        while (v == *st.begin()) {
          st.erase(*st.begin());
          v++;
        }
        while (~x && a[x] < n) {
          ans[x] = a[x];
          x--;
        }
        while (y < n && b[y] < n) {
          ans[y] = b[y];
          y++;
        }
        if (~x && y < n) {
          if (c[x] < d[y]) {
            ans[x] = v;
            v++, x--;
          } else {
            ans[y] = v;
            v++, y++;
          }
        } else if (~x) {
          ans[x] = v;
          v++, x--;
        } else {
          ans[y] = v;
          v++, y++;
        }
      }
      for (int i = 0; i < n; i++) {
        if (ans[i] == -1) {
          ans[i] = std::max(a[i], b[i]);
        }
      }
    }
  }
  return ans;
}

} // namespace AmaoFox

void init(int c, int t) {
}

std::vector<int> perm(int n) {
  return AmaoFox::perm(n);
}
