#include "perm.h"

using namespace std;

const int N = 3e4 + 10;

int TestID, id, l, r, stk[N], top;

void init(int c, int t) {
  TestID = c;
  return;
}

vector<int> perm (int n) {
  top = 0;
  vector<int> ans;
  for (int i = 0; i < n; i++) ans.push_back(n);
  if (TestID >= 9 && TestID <= 10) {
    ans[0] = 0;
    int lst = 1;
  } else if (TestID >= 11 && TestID <= 12) {
    l = 0, r = n - 1;
    while (l < r) {
      int mid = (l + r) >> 1;
      if (query(l, mid)) r = mid;
      else l = mid + 1;
    }
    id = l, ans[id] = 0;
    for (int now = 2, i = id - 1, j = id + 1, p = -1, q = -1; now <= n; now++) {
      if (i < 0) ans[j++] = now - 1;
      else if (j == n) ans[i--] = now - 1;
      else {
        if (p == -1) p = query(i, id);
        if (q == -1) q = query(id, j);
        if (p == now) ans[i--] = now - 1, p = -1;
        else ans[j++] = now - 1, q = -1;
      }
    }
  } else {
    l = 0, r = n - 1;
    while (l < r) {
      int mid = (l + r) >> 1;
      if (query(l, mid)) r = mid;
      else l = mid + 1;
    }
    id = l, ans[id] = 0;
    for (int lst = 1, l = id, r = id; lst < n; ) {
      if (query(l, n - 1) > lst) {
        while (r < n) {
          r++;
          int now = query(l, r);
          if (now > lst) {
            ans[r] = lst, lst++;
            while (lst < now) ans[stk[top]] = lst, lst++, top--;
            break;
          } else stk[++top] = r;
        }
      } else {
        while (l > 0) {
          l--;
          int now = query(l, r);
          if (now > lst) {
            ans[l] = lst, lst++;
            while (lst < now) ans[stk[top]] = lst, lst++, top--;
            break;
          } else stk[++top] = l;
        }
      }
    }
  }
  return ans;
}
