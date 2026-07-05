#include <bits/stdc++.h>

using u32 = unsigned; using u64 = unsigned long long; constexpr u32 N{55}, K{2002};

u32 c, t, n, k; char s[N];

namespace BF
{
  inline bool chk(u32 x, u32 n, u32 y, u32 m) { for (u32 i{0}; i + n <= m; i++) { if ((x & (y >> i)) == x) { return true; } } return false; }
  inline bool cmp(u32 y, u32 m, u32 x, u32 n) { if (m >= n) { y >>= m - n; return y < x; } else { y <<= n - m; return y <= x; } }
  inline void solve(void)
  {
    std::cin >> n >> k >> &s[1]; u32 x{0}; for (u32 i{0}; i < n; i++) { if (s[n - i] == '1') { x |= (1 << i); } }
    for (u32 i{n}; i <= 15; i++) for (u32 y{0}; y < (1 << i); y++)
    {
      if (!chk(x, n, y, i)) { continue; } u32 c{0};
      for (u32 j{1}; j <= i; j++) { u32 z{y & ((1 << j) - 1)}; for (u32 l{j}; l; l--, z >>= 1) { c += cmp(z, l, x, n); } }
      if (c == k) { for (u32 j{i - 1}; ~j; j--) { std::cout << ((y >> j) & 1); } std::cout << '\n'; return; }
    }
    std::cout << "Impossible\n";
  }
}

namespace _0
{
  u32 d[2][K], p[2][K], q[2][K], r[2][K];
  inline void solve(void)
  {
    std::cin >> n >> k >> s; for (u32 i : {0, 1}) { memset(d[i], -1, (k + 1) << 2); } d[0][0] = 0;
    for (u32 i{1}, x{0}; ; i++)
    {
      if (i < n) { x += i; } else { x += n - 1; } if (x > k) { break; }
      if (i < n)
      { for (u32 j{0}; j + x <= k; j++) { if (~d[0][j] && d[0][j] + i + 1 < d[0][j + x]) { d[0][j + x] = d[0][j] + i + 1; p[0][j + x] = 0; q[0][j + x] = i; r[0][j + x] = j; } } }
      else for (u32 j{0}; j + x <= k; j++) for (u32 t : {0, 1}) if (~d[t][j] && d[t][j] + i + 1 < d[1][j + x])
      { d[1][j + x] = d[t][j] + i + 1; p[1][j + x] = t; q[1][j + x] = i; r[1][j + x] = j; }
    }
    if (!~d[1][k]) { std::cout << "Impossible\n"; return; }
    for (u32 t{1}; k; ) { for (u32 i{0}; i < q[t][k]; i++) { std::cout << '0'; } u32 s{t}, _{k}; t = p[s][_]; k = r[s][_]; std::cout << "1\n"[!k]; }
  }
}

signed main(void)
{
  freopen("string.in", "r", stdin); freopen("string.out", "w", stdout); std::cin.tie(nullptr) -> sync_with_stdio(false); std::cin >> c >> t; assert(c <= 12);
  if (c <= 3) { while (t--) { BF::solve(); } } else if (c <= 6) { while (t--) { _0::solve(); } }
}
