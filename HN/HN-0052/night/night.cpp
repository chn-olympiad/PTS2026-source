// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o night night.cpp && ./night
#include <bits/stdc++.h>

// #define int int64_t

const int kMaxN = 505;

int cid, n, m;
int a[kMaxN], b[kMaxN], pre[kMaxN];

bool check() {
  for (int i = 1; i <= n; ++i) {
    bool f[kMaxN][kMaxN / 2];
    static std::unordered_map<int, bool> mp[kMaxN];
    memset(f, 0, sizeof(f));
    for (int j = 0; j <= m; ++j) mp[j].clear();
    f[i - 1][0] = 1, mp[0][pre[i - 1]] = 1;
    for (int j = i; j <= i + n - 1; ++j) {
      for (int k = 1; k <= m; ++k) {
        if (mp[k - 1].count(pre[j] ^ b[k])) {
          f[j][k] = mp[k][pre[j]] = 1;
        }
      }
    }
    if (f[i + n - 1][m]) return 1;
  }
  return 0;
}

namespace Sub1 {
std::vector<int> res;

void dfs(std::vector<int> a, std::vector<int> st) {
  if (res.size()) return;
  if (a.size() == m) {
    bool fl = 1;
    for (int i = 1; i <= m; ++i) fl &= (a[i - 1] == b[i]);
    if (fl) res = st;
    return;
  }
  // 1
  {
    std::vector<int> tmp, stt = st;
    for (int i = 2; i < a.size(); ++i) tmp.emplace_back(a[i]);
    tmp.emplace_back(a[0] ^ a[1]);
    stt.emplace_back(1);
    dfs(tmp, stt);
  }
  {
    std::vector<int> tmp, stt = st;
    tmp.emplace_back(a[a.size() - 2] ^ a.back());
    for (int i = 0; i < a.size() - 2; ++i) tmp.emplace_back(a[i]);
    stt.emplace_back(2);
    dfs(tmp, stt);
  }
}

void solve() {
  res.clear();
  std::vector<int> vec;
  for (int i = 1; i <= n; ++i) vec.emplace_back(a[i]);
  dfs(vec, {});
  if (res.size()) {
    std::cout << "Yes\n";
    for (auto x : res) std::cout << x << ' ';
    std::cout << '\n';
  } else {
    std::cout << "No\n";
  }
}
} // namespace Sub1

namespace Sub2 {
void solve() {
  std::cout << "Yes\n";
  for (int i = 1; i <= n - 1; ++i) std::cout << 1 << ' ';
  std::cout << '\n';
}
} // namespace Sub2

void dickdreamer() {
  std::cin >> n >> m;
  int sum = 0;
  for (int i = 1; i <= n; ++i) std::cin >> a[i], a[i + n] = a[i], sum ^= a[i];
  for (int i = 1; i <= m; ++i) std::cin >> b[i], sum ^= b[i];
  for (int i = 1; i <= 2 * n; ++i) pre[i] = a[i] ^ pre[i - 1];
  if (sum != 0) return void(std::cout << "No\n");
  if (n == m) {
    bool fl = 1;
    for (int i = 1; i <= n; ++i) fl &= (a[i] == b[i]);
    if (!fl) return void(std::cout << "No\n");
    else return void(std::cout << "Yes\n\n");
  }
  if (cid >= 1 && cid <= 2) return Sub1::solve();
  else if (m == 1) return Sub2::solve();
  if (check()) {
    std::cout << "Yes\n";
    for (int i = 1; i <= n - m; ++i) std::cout << 1 << ' ';
    std::cout << '\n';
  } else {
    std::cout << "No\n";
  }
}

int32_t main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  int T = 1;
  std::cin >> cid >> T;
  while (T--) dickdreamer();
  // std::cerr << 1.0 * clock() / CLOCKS_PER_SEC << "s\n";
  return 0;
}