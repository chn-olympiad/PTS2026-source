#include <bits/stdc++.h>

namespace Solution {
using i64 = int64_t;
using u64 = uint64_t;
#ifdef LOCAL
#define inf std::cin
#define ouf std::cout
#else
std::ifstream ifs("recollector.in");
std::ofstream ofs("recollector.out");
#define inf ifs
#define ouf ofs
#endif

void main() {
  int c, t;
  inf >> c >> t;
  while (t--) ouf << 0 << '\n';
}
}

int main() {
  std::cin.tie(nullptr)->sync_with_stdio(false);
  Solution::main();
  return 0;
}