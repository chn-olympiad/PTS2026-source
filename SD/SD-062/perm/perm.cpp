#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define fo(i, a, b) for (int i = (a); i <= (b); i++)
#define of(i, a, b) for (int i = (a); i <= (b); i++)
using arr = vector<int>;
int c, T, n;
namespace sub9_10 {
arr main() {
  arr q (n + 1), p (n);
  fo (i, 0, n - 1) q[i] = query (0, i);
  q[n] = n;
  int l = 1;
  p[0] = 1;
  fo (i, 1, n - 1) {
    if (q[i] != q[i - 1])
      p[i] = l, l = q[i];
  }
  of (i, n - 2, 1) {
    if (p[i] == 0)
      p[i] = p[i + 1] + 1;
  }
  return p;
}
}
namespace sub11_12 {
arr main() {
  arr p (n);
  int l = -1, r = -1;
  fo (i, 0, n - 1) if (query (i, i) == 1) l = i, r = i;
  p[l] = 0;
  int cur = 1;
  assert (l != -1);
  while (l > 0 || r < n - 1) {
    while (l > 0 && query (l - 1, r) == cur + 1) l--, p[l] = cur, cur++;
    while (r < n - 1 && query (l, r + 1) == cur + 1) r++, p[r] = cur, cur++;
  }
  return p;
}
}
namespace sub123 {
constexpr int N = 12;
int f[N][N];
struct Mex {
  int buc[N], nxt;
  Mex() {
    memset (buc, 0, sizeof buc), nxt = 0;
  }
  void ins (int x) {
    buc[x] = 1;
    while (buc[nxt])++nxt;
  }
};
vector<int> main() {
  fo (i, 0, n - 1) fo (j, i, n - 1)  f[i][j] = query (i, j);
  arr p;
  fo (i, 0, n - 1) p.push_back (i);
  do {
    int flg = 0;
    fo (i, 0, n - 1) {
      Mex M;
      fo (j, i, n - 1) {
        M.ins (p[j]);
        if (M.nxt != f[i][j]) {
          flg = 1;
          break;
        }
      }
      if (flg == 1)  break;
    }
    if (flg == 0)
      break;
  } while (next_permutation (p.begin(), p.end() ) );
  return p;
}

}

void init (int c, int t) {
  ::c = c, ::T = t;
}

std::vector<int> perm (int n) {
  ::n = n;
  if (1 <= c && c <= 3)
    return sub123::main();
  if (11 <= c && c <= 12)
    return sub11_12::main();
  if (9 <= c && c <= 10)
    return sub9_10::main();
  return {};
}
