#include <bits/stdc++.h>
#define ALL(v) begin(v), end(v)
#define PAR(v, l, r) v.data() + l, v.data() + r

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

const int N = 255;

int n, m;
std::array<int, N> a, b;

void Proc() {
  std::cin >> n >> m;
  for (int i = 1; i <= n; ++i) std::cin >> a[i];
  for (int i = 1; i <= m; ++i) std::cin >> b[i];

  if (m == 1) {
    int x = 0;
    for (int i = 1; i <= n; ++i) x ^= a[i];
    if (x == b[1]) {
      std::cout << "Yes\n";
      for (int i = 1; i < n; ++i) std::cout << "1 ";
      std::cout << '\n';
    } else
      std::cout << "No\n";
    return;
  }

  for (int s = 0; s < (1 << (n - m)); ++s) {
    std::vector<int> p(n * 3 + 1);
    for (int i = 1; i <= n; ++i) p[n + i] = a[i];
    int l = n + 1, r = n + n;
    for (int i = 0; i < n - m; ++i)
      if (s >> i & 1)
        p[--l] = p[r] ^ p[r - 1], r -= 2;
      else
        p[++r] = p[l] ^ p[l + 1], l += 2;
    bool suc = true;
    for (int i = l; i <= r; ++i) suc &= p[i] == b[i - l + 1];
    if (suc) {
      std::cout << "Yes\n";
      for (int i = 0; i < n - m; ++i) std::cout << (s >> i & 1) + 1 << ' ';
      return void(std::cout << '\n');
    }
  }
  std::cout << "No\n";
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int c, t;
  std::cin >> c >> t;
  while (t--) Proc();

  return 0;
}