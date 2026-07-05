#include <bits/stdc++.h>

using u32 = unsigned; constexpr u32 N{252};

u32 c, t, n, m, a[N], b[N];

namespace BF
{
  inline bool chk(std::list<u32> &c) { auto it{c.begin()}; for (u32 i{0}; i < m; i++) { if (*it != b[i]) { return false; } it++; } return true; }
  inline void solve(void)
  {
    std::cin >> n >> m; for (u32 i{0}; i < n; i++) { std::cin >> a[i]; } for (u32 i{0}; i < m; i++) { std::cin >> b[i]; }
    for (u32 o{0}; o < (1 << (n - m)); o++)
    {
      std::list<u32> c(a, a + n);
      for (u32 i{n}, op{o}; i > m; i--, op >>= 1)
      {
        if (op & 1) { u32 x{c.back()}; c.pop_back(); u32 y{c.back()}; c.pop_back(); c.emplace_front(x ^ y); }
        else { u32 x{c.front()}; c.pop_front(); u32 y{c.front()}; c.pop_front(); c.emplace_back(x ^ y); }
      }
      if (chk(c)) { std::cout << "Yes\n"; for (u32 i{n}, op{o}; i > m; i--, op >>= 1) { std::cout << (op & 1) + 1 << ' '; } std::cout << '\n'; return; }
    }
    std::cout << "No\n";
  }
}

namespace m1
{
  inline void solve(void)
  {
    std::cin >> n >> m; u32 s{0}; for (u32 i{0}; i < n; i++) { std::cin >> a[i]; s ^= a[i]; } for (u32 i{0}; i < m; i++) { std::cin >> b[i]; }
    if (s == b[0]) { std::cout << "Yes\n"; for (u32 i{1}; i < n; i++) { std::cout << "1 "; } std::cout << '\n'; } else { std::cout << "No\n"; }
  }
}

signed main(void)
{
  freopen("night.in", "r", stdin); freopen("night.out", "w", stdout); std::cin.tie(nullptr) -> sync_with_stdio(false); std::cin >> c >> t;
  if (c <= 2) { while (t--) { BF::solve(); } } else if (c == 3) { while (t--) { m1::solve(); } }
}
