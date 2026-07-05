// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o string string.cpp && ./string
#include <bits/stdc++.h>

// #define int int64_t

const int kMaxN = 155, kMaxK = 2e3 + 5, kMaxT = kMaxN * kMaxN / 2;

int cid, n, k, cnt;
int nxt[kMaxT][2], fa[kMaxT];
std::bitset<kMaxK> f[kMaxN][kMaxT][2][2];
std::string s, str[kMaxT];
std::map<std::string, int> mp;
std::vector<int> G[kMaxT];
std::tuple<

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

void dfs(int u, int now0 = 0, int now1 = 0) {
  std::string tmp = '0' + str[u];
  if (mp.count(tmp)) now0 = mp[tmp];
  tmp = '1' + str[u];
  if (mp.count(tmp)) now1 = mp[tmp];
  nxt[u][0] = now0, nxt[u][1] = now1;
  for (auto v : G[u]) {
    dfs(v, now0, now1);
  }
}

void getstr() {
  for (int i = 1; i <= cnt; ++i) G[i].clear();
  cnt = 0, mp.clear();
  for (int i = 1; i <= n; ++i) {
    std::string now = "";
    int lst = 0;
    for (int j = i; j <= n; ++j) {
      now += s[j];
      if (!mp.count(now)) {
        str[mp[now] = ++cnt] = now;
        fa[cnt] = lst;
      }
      lst = mp[now];
    }
  }
  for (int i = 1; i <= cnt; ++i) G[fa[i]].emplace_back(i);
  dfs(0);
  for (int i = 1; i <= cnt; ++i) std::cerr << str[i] << ' ' << str[nxt[i][0]] << ' ' << str[nxt[i][1]] << '\n';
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

namespace Sub2 {
// bool f[]

void solve() {

}
} // namespace Sub2

void dickdreamer() {
  std::cin >> n >> k >> s;
  s = " " + s;
  if (getcnt(s) > k) return void(std::cout << "Impossible\n");
  cnt = 0, getstr();
  if (n <= 10) Sub2::solve();
  // if (cid <= 3) return Sub1::solve();
  std::cerr << "---------------\n";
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