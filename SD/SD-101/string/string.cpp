#include <bits/stdc++.h>

namespace Solution {
using i64 = int64_t;
using u64 = uint64_t;
#ifdef LOCAL
#define inf std::cin
#define ouf std::cout
#else
std::ifstream ifs("string.in");
std::ofstream ofs("string.out");
#define inf ifs
#define ouf ofs
#endif

static constexpr int N = 205, K = 3002, L = 16;

int sqr(int s) {
  if (s < 0) return -1;
  int t = std::sqrt(s);
  if (t * t == s) return t;
  return -1;
}
int div2(int s) {
  if (s < 0) return -1;
  if (s % 2 == 0) return s / 2;
  return -1;
}

bool fd(const std::string &src, const std::string &dst) {
  int len = dst.size();
  for (int i = 0; i < (int) (src.size()) - len + 1; ++i) {
    if (src.substr(i, len) == dst) return true;
  }
  return false;
}
bool fdEx(const std::string &src, const std::string &dst, int k) {
  int len = dst.size(), cnt = 0;
  std::string t {};
  t.reserve(len);
  for (int i = 0; i < (int) (src.size()); ++i) {
    t.clear();
    for (int j = 0; j < (int) (src.size()); ++j) {
      if (i + j >= (int) (src.size())) break;
      t += src[i + j];
      if (t < dst) ++cnt;
      // else if (t > dst) break;
    }
  }
  // std::cerr << cnt << '\n';
  return cnt == k;
}

int n, k;
std::string s, origres, res;

bool tSolve(int len) {
  int up = (1 << len);
  std::string t {};
  t.reserve(len);
  for (int msk = 0; msk < up; ++msk) {
    t.clear();
    for (int i = 1; i <= len; ++i) {
      t += ( ((msk >> (i - 1)) & 1) ? '1' : '0' );
    }
    if (fd(t, s) and fdEx(t, s, k)) {
      ouf << t << '\n';
      return true;
    }
  }
  return false;
}

void solveb() {
  inf >> n >> k >> s;
  for (int i = n; i < L; ++i) {
    if (tSolve(i)) return;
  }
  ouf << "Impossible\n";
}

std::string cal(int lst) {
  std::string res1 = origres;
  for (int len = n - 1; lst > 0 and len > 0; --len) {
    int cur = (len + 1) * len / 2;
    while (lst >= cur) {
      lst -= cur;
      // ouf << '1';
      res1 += '1';
      for (int _ = 1; _ <= len; ++_) {
        // ouf << '0';
        res1 += '0';
      }
    }
  }
  // assert(lst == 0);
  return res1;
}

void solve0(bool alr = false) {
  if (!alr) inf >> n >> k >> s;
  k -= (n + 1) * n / 2 - 1;
  if (k < 0) {
    ouf << "Impossible\n";
    return;
  }
  // ouf << s;
  res = s;
  
  int nxt = k / (n - 1);
  int lst = k % (n - 1);
  for (int _ = 1; _ <= nxt; ++_) {
    // ouf << '0';
    res += '0';
  }

  origres = res;
  res = cal(lst);
  if (nxt >= 2) {
    origres.pop_back();
    origres.pop_back();
    std::string t = cal(lst + 2 * (n - 1));
    if (t.size() < res.size()) {
      res = t;
    }
    origres += "00";
  }
  if (nxt >= 1) {
    origres.pop_back();
    std::string t = cal(lst + n - 1);
    if (t.size() < res.size()) {
      res = t;
    }
  }
  
  ouf << res << '\n';
}

// class SolveError {};
std::vector<std::string> ans;
void t1Solve() {
  std::string p{};
  p.reserve(N * 2);
  // int fix = 4 * n * n + 1 - 4 * n + 8 * k;
  int fix = 9 - 8 * n + 8 * k;
  // std::cerr << fix << '\n';
  for (int y = 0; 8 * y <= fix; ++y) {
    int delta = sqr(fix - 8 * y);
    if (delta == -1) continue;
    int x = div2(1 - 2 * n + delta);
    if (x == -1) continue;
    int z = x - y;
    for (int _ = 1; _ <= y; ++_) {
      p += '0';
    }
    p += s;
    for (int _ = 1; _ <= z; ++_) {
      p += '0';
    }
    // if (!fdEx(p, s, k)) continue;
    // return p;
    ans.push_back(p);
    p.clear();
  }
  // throw SolveError {};
}

void solve1(bool alr = false) {
  if (!alr) inf >> n >> k >> s;

  int curr = (n + 1) * n / 2 - 1;
  if (curr > k) {
    ouf << "Impossible\n";
    return;
  } else if (curr == k) {
    ouf << s << '\n';
    return;
  }

  ans.clear();
  for (int _ = 1; _ <= 4; ++_) {
    t1Solve();
    ++n;
    s += '1';
  }
  std::sort(ans.begin(), ans.end(), [](const std::string &x1, const std::string &x2) {
    return x1.size() < x2.size();
  });
  if (ans.empty()) ouf << "Impossible\n";
  else ouf << *ans.begin() << '\n';
}
int rem = 0;
void t2Solve() {
  std::string p{};
  p.reserve(N * 2);
  int fix = 4 * n * n + 8 * k - 4 * rem * (rem - 1) - 8 * n + 8;
  // int len = n - rem;
  // int fix2 = n * len + ( (len + 1 - 2 * k) * len + k * (k - 1) + (k + 2) * n + k + 1 ) / 2; // + (len - k) y
  // std::cerr << fix2 << '\n';
  // std::cerr << fix << '\n';
  for (int y = 0; 8 * n * y <= fix; ++y) {
    // int delta2 = sqr(fix2 + 2 * (len - k + 1) * y);
    // int x2 = div2(k - len + delta2);
  //   if (x2 == -1) continue;

    int delta = sqr(fix - 8 * n * y);
    if (delta == -1) continue;

    int x = div2(2 * n + delta);
    int z;
    if (x != -1) {
      z = x - y;
      for (int _ = 1; _ <= y; ++_) {
        p += '0';
      }
      p += s;
      for (int _ = 1; _ <= z; ++_) {
        p += '0';
      }
      ans.push_back(p);
    }
    p.clear();

    x = div2(2 * n - delta);
    if (x != -1) {
      z = x - y;
      for (int _ = 1; _ <= y; ++_) {
        p += '0';
      }
      p += s;
      for (int _ = 1; _ <= z; ++_) {
        p += '0';
      }
      ans.push_back(p);
      p.clear();
    }
  }
}

void solve2() {
  inf >> n >> k >> s;

  if (*s.begin() == '1') {
    solve1(true);
    return;
  } else if (*--s.end() == '0') {
    solve0(true);
    return;
  }
  rem = 0;
  for (char i : s) {
    if (i == '0') ++rem;
    else break;
  }

  ans.clear();
  for (int _ = 1; _ <= 5; ++_) {
    t2Solve();
    ++n;
    s += '1';
  }
  std::sort(ans.begin(), ans.end(), [](const std::string &x1, const std::string &x2) {
    return x1.size() < x2.size();
  });
  if (ans.empty()) ouf << "Impossible\n";
  else ouf << *ans.begin() << '\n';

}

void main() {
  // fdEx(s1, s2, 0);
  int c, t;
  inf >> c >> t;
  if (c <= 3) {
    while (t--) {
      solveb();
    }
  } else if (4 <= c and c <= 6) {
    while (t--) {
      solve0();
    }
  } else if (7 <= c and c <= 9) {
    while (t--) {
      solve1();
    }
  } else if (10 <= c) {
    while (t--) {
      solve2();
    }
  }
}
}

int main() {
  std::cin.tie(nullptr)->sync_with_stdio(false);
  Solution::main();
  return 0;
}