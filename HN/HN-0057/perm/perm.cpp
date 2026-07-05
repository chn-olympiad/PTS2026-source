#include "perm.h"

const int kN = 3e4 + 5;

std::vector<int> z, ans;
int a[kN];

void init (int c, int t) {
  return ;
}

std::vector<int> perm (int n) {
  for (int i = 0; i < n; ++i) a[i] = 0;
  z.clear ();
  a[0] = query (1, n - 1);
  a[n - 1] = query (0, n - 2);

  int st = 0;
  if (a[0] == 0) st = 0;
  else if (a[n - 1] == 0) st = n - 1;
  else {
    int l = -1, r = n;
    for (int mid; l + 1 < r; query (0, mid) != 0 ? (r = mid) : (l = mid)) {
      mid = l + r >> 1;
    }
    st = r;
  }

  for (int i = 1, lt = st, rt = st, tmp = 1; i < n; ++i) {
    if (a[0] == i) {
      for (int j = 1; j < lt; ++j) {
        z.push_back (j);
      }
      lt = std::min (lt, 0);
      tmp = query (lt, rt);
    } else if (a[n - 1] == i) {
      for (int j = rt + 1; j < n - 1; ++j) {
        z.push_back (j);
      }
      rt = std::max (rt, n - 1);
      tmp = query (lt, rt);
    } else {
      if (tmp > i) {
        a[z[z.size () - 1]] = i;
        z.pop_back ();
      } else {
        int t1 = query (lt, n - 1);
        if (t1 > i) {
          int l = rt, r = n;
          for (int mid; l + 1 < r; query (lt, mid) > i ? (r = mid) : (l = mid)) {
            mid = l + r >> 1;
          }
          a[r] = i;
          for (int j = rt + 1; j < r; ++j) {
            z.push_back (j);
          }
          rt = r;
          tmp = query (lt, rt);
        } else {
          int l = -1, r = lt;
          for (int mid; l + 1 < r; query (mid, rt) > i ? (l = mid) : (r = mid)) {
            mid = l + r >> 1;
          }
          a[l] = i;
          for (int j = l + 1; j < lt; ++j) {
            z.push_back (j);
          }
          lt = l;
          tmp = query (lt, rt);
        }
      }
    }
  }

  ans.clear ();
  for (int i = 0; i < n; ++i) ans.push_back (a[i]);

  return ans;
}