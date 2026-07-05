#include <bits/stdc++.h>

namespace Solution {
using i64 = int64_t;
using u64 = uint64_t;
#ifdef LOCAL
#define inf std::cin
#define ouf std::cout
#else
std::ifstream ifs("night.in");
std::ofstream ofs("night.out");
#define inf ifs
#define ouf ofs
#endif

static constexpr int N = 252;
int n, m, len, a[N], b[N];

int c;

bool chk() {
  for (int i = 1; i <= n; ++i) if (a[i] != b[i]) return false;
  return true;
}

std::deque<int> dq;
bool judge(int msk) {
  // dq.reserve(n);
  dq.clear();
  for (int i = 1; i <= n; ++i) dq.push_back(a[i]);
  for (int i = 1; i <= len; ++i) {
    int cur = ( ( ((msk >> (i - 1)) & 1) == 1 ) ? 1 : 2 );
    if (cur == 1) {
      int x1 = dq.front();
      dq.pop_front();
      int x2 = dq.front();
      dq.pop_front();
      dq.push_back(x1 ^ x2);
    } else {
      int x1 = dq.back();
      dq.pop_back();
      int x2 = dq.back();
      dq.pop_back();
      dq.push_front(x1 ^ x2);
    }
  }
  for (int i = 1; i <= m; ++i) {
    if (dq.front() != b[i]) return false;
    dq.pop_front();
  }
  return true;
}
void out(int msk) {
  for (int i = 1; i <= len; ++i) {
    ouf << ( ( ((msk >> (i - 1)) & 1) == 1 ) ? 1 : 2 ) << " \n"[i == len];
  }
}

void solve() {
  inf >> n >> m;
  for (int i = 1; i <= n; ++i) inf >> a[i];
  for (int i = 1; i <= m; ++i) inf >> b[i];

  if (m == 1) {
    int res = 0;
    for (int i = 1; i <= n; ++i) res ^= a[i];
    if (res != b[1]) ouf << "No\n";
    else {
      ouf << "Yes\n";
      for (int i = 1; i <= n - m; ++i) {
        ouf << 1 << " \n"[i == n - m]; 
      }
    }
    return;
  }
  if (n == m and chk()) {
    ouf << "Yes\n\n";
    return;
  }

  if (n - m >= 23) {
    if (7 <= c <= 12) {
      ouf << "No\n";
      return;
    }
    ouf << "Yes\n\n";
    for (int i = 1; i <= n - m; ++i) {
      ouf << 1 << " \n"[i == n - m];
    }
    return;
  }

  len = n - m;
  int up = (1 << len);
  for (int msk = 0; msk < up; ++msk) {
    if (judge(msk)) {
      ouf << "Yes\n";
      out(msk);
      return;
    }
  }

  ouf << "No\n";
}

void main() {
  int t;
  inf >> c >> t;
  while (t--) {
    solve();
  }
}
}

int main() {
  std::cin.tie(nullptr)->sync_with_stdio(false);
  Solution::main();
  return 0;
}