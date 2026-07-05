#include "bits/stdc++.h"

int main(int argc, char* argv[]) { return 0; }

struct icecream {
  using ll = long long;
  using vi = std::vector<int>;
  using vl = std::vector<ll>;

  void brute() {
    int n = reed;
    int k = reed;
    std::string s = reed;
    for (auto& i : s) i -= '0';
    for (int i = n; i <= 15; i++) {
      for (int msk = 0; msk < (1 << i); msk++) {
        std::string t;
        for (int j = 0; j < i; j++) t.push_back(msk >> j & 1);
        if (t.find(s) == t.npos) continue;
        int cnt = 0;
        for (int l = 0; l < i; l++) {
          std::string temp;
          for (int r = l; r < i; r++) {
            temp.push_back(t[r]);
            if (temp < s) cnt++;
          }
        }
        if (cnt != k) continue;
        for (auto& i : t) i += '0';
        std::cout << t << "\n";
        return;
      }
    }
    std::cout << "Impossible\n";
  }

  int bar(int len, int n) {
    return (2 * len - std::min(len, n - 1) + 1) * std::min(len, n - 1) / 2;
  }

  void foo() {
    int n = reed;
    int k = reed;
    std::string s = reed;
    if (n == 1 || (n + 2) * (n - 1) / 2 > k) {
      std::cout << "Impossible\n";
      return;
    }
    vi f(k + 1, 1e9);
    vi trans(k + 1, -1);
    for (int len = n; bar(len, n) <= k; len++) f[bar(len, n)] = trans[bar(len, n)] = len;
    for (int i = 0; i <= k; i++) {
      for (int j = 1; i + bar(j, n) <= k; j++) {
        if (f[i] + 1 + j < f[i + bar(j, n)]) {
          f[i + bar(j, n)] = f[i] + 1 + j;
          trans[i + bar(j, n)] = j;
        }
      }
    }
    std::string tar;
    while (k > 0) {
      tar += std::string(trans[k], '0');
      tar.push_back('1');
      k -= bar(trans[k], n);
    }
    tar.pop_back();
    std::cout << tar << "\n";
  }

  void main(int c) {
    if (c <= 3) brute();
    else foo();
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
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    std::cin.tie(nullptr)->sync_with_stdio(false);
  }
} icecream;
