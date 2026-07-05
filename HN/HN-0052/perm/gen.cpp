// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o gen gen.cpp && ./gen
#include <bits/stdc++.h>

// #define int int64_t

std::mt19937 rnd(std::random_device{}());

void dickdreamer() {
  int cid = 0, T = 10;
  std::cout << cid << ' ' << T << '\n';
  while (T--) {
    static int p[30005];
    int n = rnd() % 1000 + 1;
    std::iota(p, p + n, 0);
    std::shuffle(p, p + n, rnd);
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) std::cout << p[i] << ' ';
    std::cout << '\n';
  }
}

int32_t main() {
  freopen("perm.in", "w", stdout);
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  int T = 1;
  // std::cin >> T;
  while (T--) dickdreamer();
  // std::cerr << 1.0 * clock() / CLOCKS_PER_SEC << "s\n";
  return 0;
}