#include <bits/stdc++.h>

using u32 = unsigned;

signed main(void)
{
  std::random_device seed; std::mt19937 rnd(seed()); u32 c{0}, t{1}, n{100}; std::cout << c << ' ' << t << '\n';
  while (t--)
  {
    std::cout << n << '\n'; u32 l{rnd() % n}, r{l}, x{0}; std::vector<u32> a(n); a[l] = x++;
    while (x < n) { if (r < n - 1 && (!l || (rnd() & 1))) { a[++r] = x++; } else { a[--l] = x++; } }
    for (u32 x : a) { std::cout << x << " \n"[x == a.back()]; }
  }
}
