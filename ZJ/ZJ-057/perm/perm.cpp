#include <bits/stdc++.h>
#include "perm.h"

int c;
void init(int c, int) { ::c = c; }
std::map<int, int> mem[30000];
inline int ask(int l, int r) { if (mem[l].find(r) == mem[l].end()) { mem[l][r] = query(l, r); } return mem[l][r]; }
std::vector<int> perm(int n)
{
  for (int i{0}; i < n; i++) { mem[i].clear(); } std::vector<int> a(n, -1); int l{0}, r{n - 1};
  while (l < r) { int m{(l + r) >> 1}; if (ask(l, m)) { r = m; } else { l = m + 1; } } a[l] = 0; int x{1};
  if (c == 11 || c == 12)
  {
    while (l || r < n - 1)
    {
      if (l) { if (r == n - 1) { while (l) { a[--l] = x++; } break; } int y{ask(0, r)}; while (x < y) { a[--l] = x++; } a[++r] = x++; }
      else { while (r < n - 1) { a[++r] = x++; } break; }
    }
    return a;
  }
  while (l || r < n - 1)
  {
    if (l && (r == n - 1 || ask(0, r) > x))
    {
      int s{1}, t{1}; while (ask(l - s, r) == x) { t = s + 1; s <<= 1; if (s > l) { s = l; break; } }
      while (s > t) { int m{(s + t) >> 1}; if (ask(l - m, r) > x) { s = m; } else { t = m + 1; } }
      l -= s; int y{ask(l, r)}; for (int i{x}, j{l}; i < y; i++) { while (~a[j]) { j++; } a[j] = i; } x = y;
    }
    else
    {
      int s{1}, t{1}; while (ask(l, r + t) == x) { s = t + 1; t <<= 1; if (r + t >= n) { t = n - r - 1; break; } }
      while (s < t) { int m{(s + t) >> 1}; if (ask(l, r + m) > x) { t = m; } else { s = m + 1; } }
      r += s; int y{ask(l, r)}; for (int i{x}, j{r}; i < y; i++) { while (~a[j]) { j--; } a[j] = i; } x = y;
    }
  }
  return a;
}
