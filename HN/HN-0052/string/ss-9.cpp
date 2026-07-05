// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o string string.cpp && ./string
#include <bits/stdc++.h>

// #define int int64_t

const int kMaxN = 155, kMaxK = 2e3 + 5, kMaxT = kMaxN * kMaxN / 2;

int cid, n, k;
std::string s;

int getcnt(std::string t) {
  int cnt = 0, len = (int)t.size() - 1;
  for (int i = 1; i <= len; ++i) {
    int now = 0;
    for (int j = i; j <= len && now < n; ++j) {
      if (t[j] == s[now + 1]) ++now;
      else if (t[j] < s[now + 1]) {
        cnt += len - j + 1;
        break;
      } else if (t[j] > s[now + 1]) {
        break;
      }
      if (now < n) ++cnt;
    }
  }
  return cnt;
}

namespace Sub1 {
void solve() {
  for (int len = 1; len <= 15; ++len) {
    for (int st = 0; st < (1 << len); ++st) {
      std::string t = " ";
      for (int i = 1; i <= len; ++i) {
        t += (st >> (i - 1) & 1) + '0';
      }
      int cnt = 0;
      bool fl = 0;
      for (int i = 1; i <= len; ++i) {
        int now = 0;
        for (int j = i; j <= len && now < n; ++j) {
          if (t[j] == s[now + 1]) ++now;
          else if (t[j] < s[now + 1]) {
            cnt += len - j + 1;
            break;
          } else if (t[j] > s[now + 1]) {
            break;
          }
          if (now < n) ++cnt;
        }
        fl |= (now == n);
      }
      if (cnt == k && fl) {
        for (int i = 1; i <= len; ++i) std::cout << t[i];
        std::cout << '\n';
        return;
      }
    }
  }
  std::cout << "Impossible\n";
}
} // namespace Sub1

std::bitset<kMaxK> f[kMaxK][kMaxN][2];
std::bitset<kMaxK> g[kMaxK][700][2];
namespace Sub2 {
void solve() {
  f[0][0][0][0] = 1;
  int si = -1, sj = -1, so = 1, sk = k;
  for (int i = 1; i <= k; ++i) {
    for (int j = 0; j <= n; ++j) {
      if (f[i - 1][j][1][k] == 1) {
        si = i - 1, sj = j; break;
      }
    }
    if (sj != -1) break;
    for (int j = 0; j <= n; ++j)
      for (int o = 0; o < 2; ++o)
        f[i][j][o].reset();
    for (int j = 0; j <= n; ++j) {
      for (int o = 0; o < 2; ++o) {
        for (int c = 0; c < 2; ++c) {
          int j1 = (c == 0 ? std::min(j + 1, n) : 0);
          int det = std::min(j1, n - 1);
          f[i][j1][o | (j1 == n)] |= (f[i - 1][j][o] << det);
        }
      }
    }
  }
  if (si == -1) return void(std::cout << "Impossible\n");
  std::string res;
  while (si) {
    bool fl = 0;
    for (int j = 0; j <= n; ++j) {
      if (fl) break;
      for (int o = 0; o < 2; ++o) {
        if (fl) break;
        for (int c = 0; c < 2; ++c) {
          int j1 = (c == 0 ? std::min(j + 1, n) : 0);
          int det = std::min(j1, n - 1);
          if (j1 == sj && sk >= det && (o | (j1 == n)) == so && f[si - 1][j][o][sk - det]) {
            si = si - 1, sj = j, so = o, sk = sk - det;
            res += char(c + '0');
            fl = 1; break;
          }
        }
      }
    }
    // assert(fl);
  }
  std::cout << res << '\n';
  // assert(getcnt(" " + res) == k);
}
} // namespace Sub2

namespace Sub3 {
void solve() {
  f[0][0][0][0] = 1;
  int si = -1, sj = -1, so = 1, sk = k;
  for (int i = 1; i <= k; ++i) {
    for (int j = 0; j <= n; ++j) {
      if (f[i - 1][j][1][k] == 1) {
        si = i - 1, sj = j; break;
      }
    }
    if (sj != -1) break;
    for (int j = 0; j <= n; ++j)
      for (int o = 0; o < 2; ++o)
        f[i][j][o].reset();
    for (int j = 0; j <= n; ++j) {
      for (int o = 0; o < 2; ++o) {
        for (int c = 0; c < 2; ++c) {
          int j1 = (c == 1 ? std::min(j + 1, n) : 0);
          int det = (j1 == n ? n - 1 : i);
          f[i][j1][o | (j1 == n)] |= (f[i - 1][j][o] << det);
        }
      }
    }
  }
  if (si == -1) return void(std::cout << "Impossible\n");
  std::string res;
  while (si) {
    bool fl = 0;
    for (int j = 0; j <= n; ++j) {
      if (fl) break;
      for (int o = 0; o < 2; ++o) {
        if (fl) break;
        for (int c = 0; c < 2; ++c) {
          int j1 = (c == 1 ? std::min(j + 1, n) : 0);
          int det = (j1 == n ? n - 1 : si);
          if (j1 == sj && sk >= det && (o | (j1 == n)) == so && f[si - 1][j][o][sk - det]) {
            si = si - 1, sj = j, so = o, sk = sk - det;
            res += char(c + '0');
            fl = 1; break;
          }
        }
      }
    }
    // assert(fl);
  }
  std::cout << res << '\n';
  // assert(getcnt(" " + res) == k);
}
} // namespace Sub3

namespace Sub4 {
int l, r, cnt;
int seg[700][2], pos[kMaxN][kMaxN];

void solve() {
  l = 0, r = n;
  for (int i = 1; i <= n; ++i) {
    if (s[i] == '0') {
      l = i, r = n - i;
    }
  }
  cnt = 0;
  for (int i = 0; i <= l; ++i) {
    for (int j = 0; j <= r; ++j) {
      pos[i][j] = ++cnt, seg[cnt][0] = i, seg[cnt][1] = j;
    }
  }
  if (l == n) return Sub2::solve();
  if (r == n) return Sub3::solve();
  int si = -1, sj = -1, so = 1, sk = k;
  g[0][1][0][0] = 1;
  for (int i = 1; i <= k; ++i) {
    for (int j = 0; j <= l; ++j) {
      if (g[i - 1][j][1][k] == 1) {
        si = i - 1, sj = j; break;
      }
    }
    if (sj != -1) break;
    for (int j = 0; j <= cnt; ++j)
      for (int o = 0; o < 2; ++o)
        g[i][j][o].reset();
    for (int j = 1; j <= cnt; ++j) {
      int lx = seg[j][0], ly = seg[j][1];
      for (int o = 0; o < 2; ++o) {
        for (int c = 0; c < 2; ++c) {
          if (c == 0) {
            if (lx) lx = std::min(lx + 1, l + 1);
          }
          int j1 = (c == 0 ? std::min(j + 1, n) : 0);
          int det = std::min(j1, n - 1);
          f[i][j1][o | (j1 == n)] |= (f[i - 1][j][o] << det);
        }
      }
    }
  }
  if (si == -1) return void(std::cout << "Impossible\n");
  std::string res;
  while (si) {
    bool fl = 0;
    for (int j = 0; j <= n; ++j) {
      if (fl) break;
      for (int o = 0; o < 2; ++o) {
        if (fl) break;
        for (int c = 0; c < 2; ++c) {
          int j1 = (c == 0 ? std::min(j + 1, n) : 0);
          int det = std::min(j1, n - 1);
          if (j1 == sj && sk >= det && (o | (j1 == n)) == so && f[si - 1][j][o][sk - det]) {
            si = si - 1, sj = j, so = o, sk = sk - det;
            res += char(c + '0');
            fl = 1; break;
          }
        }
      }
    }
    // assert(fl);
  }
  std::cout << res << '\n';
  // assert(getcnt(" " + res) == k);
}
} // namespace Sub4

void dickdreamer() {
  std::cin >> n >> k >> s;
  s = " " + s;
  if (getcnt(s) > k) return void(std::cout << "Impossible\n");
  if (cid <= 3) Sub1::solve();
  else if (cid >= 4 && cid <= 6) Sub2::solve();
  else if (cid >= 7 && cid <= 9) Sub3::solve();
}

int32_t main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
  int T = 1;
  std::cin >> cid >> T;
  while (T--) dickdreamer();
  // std::cerr << 1.0 * clock() / CLOCKS_PER_SEC << "s\n";
  return 0;
}