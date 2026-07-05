#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  for (int t = 0; t < 1000000; t++) {
    system("./mkdata > perm.in");
    system("./perm < perm.in > perm.out");
    freopen("perm.out", "r", stdin);
    std::string s;
    std::cin >> s;
    if (s != "Correct.") {
      break;
    }
  }

  return 0;
}