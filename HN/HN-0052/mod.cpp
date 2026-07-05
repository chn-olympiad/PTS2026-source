// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o a a.cpp && ./a
#include <bits/stdc++.h>

// #define int int64_t

int qpow(int bs, int idx = kMod - 2) {
  int ret = 1;
  for (; idx; idx >>= 1, bs = 1ll * bs * bs % kMod)
    if (idx & 1)
      ret = 1ll * ret * bs % kMod;
}

inline int add(int x, int y) { return (x + y) >= kMod ? (x + y - kMod) : (x + y); }
inline int sub(int x, int y) { return (x < y) ? (x - y + kMod) : (x - y); }
inline void inc(int &x, int y) { (x += y) >= kMod ? (x -= kMod) : x; }
inline void dec(int &x, int y) { (x -= y) < 0 ? (x += kMod) : x; }

void dickdreamer() {

}

int32_t main() {
  freopen(".in", "r", stdin);
  freopen(".out", "w", stdout);
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  int T = 1;
  // std::cin >> T;
  while (T--) dickdreamer();
  // std::cerr << 1.0 * clock() / CLOCKS_PER_SEC << "s\n";
  return 0;
}