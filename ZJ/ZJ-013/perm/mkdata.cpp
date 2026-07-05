#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::cout << 0 << " " << 10 << "\n";

  for (int t = 0; t < 10; t++) {
    int n = 20;
    std::cout << n << "\n";
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    std::shuffle(p.begin(), p.end(), rng);
    for (int i = 0; i < n; i++) {
      std::cout << p[i] << " \n"[i == n - 1];
    }
  }

  return 0;
}