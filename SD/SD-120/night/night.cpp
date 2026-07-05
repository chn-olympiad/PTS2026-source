#include "bits/stdc++.h"

int main(int argc, char* argv[]) { return 0; }

struct icecream {
  using ll = long long;
  using vi = std::vector<int>;
  using vl = std::vector<ll>;

  void main(int c) {
    int n = reed;
    int m = reed;
    vi a(n);
    for (auto& i : a) i = reed;
    vi b(m);
    for (auto& i : b) i = reed;
    int x = 0;
    for (auto i : a) x ^= i;
    if (x == b[0]) {
      std::cout << "Yes\n";
      for (int i = 0; i < n - m; i++) std::cout << "1 ";
      std::cout << "\n";
    } else {
      std::cout << "No\n";
    }
  }

  struct {
    template <typename Ty>
    operator Ty() { Ty x; std::cin >> x; return x; }
  } reed;

  ~icecream() {
    int c = reed;
    int t = reed;
    for (int $ = 0; $ < t; $++) main(c);
  }

  icecream() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    std::cin.tie(nullptr)->sync_with_stdio(false);
  }
} icecream;
