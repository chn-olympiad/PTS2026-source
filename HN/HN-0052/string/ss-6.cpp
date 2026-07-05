// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o string string.cpp && ./string
#include <bits/stdc++.h>

// #define int int64_t

const int kMaxN = 55, kMaxK = 2e3 + 5, kMaxT = kMaxN * kMaxN / 2;

int cid, n, k, cnt;
int nxt[kMaxT][2], fa[kMaxT], mxpre[kMaxT];
int f[kMaxT][kMaxK][3][2];
std::tuple<int, int, int, bool> trans[kMaxT][3][2][2];
std::tuple<int, int, int, bool, bool> pre[kMaxT][kMaxK][3][2];
std::string s, str[kMaxT];
std::map<std::string, int> mp;
std::vector<int> G[kMaxT];
std::string res;
// [det, 下一个的id, 第一个不是子串的字符, 是否有 s]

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
  for (int i = 0; i <= cnt; ++i) str[i].clear();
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
  for (int i = 0; i <= cnt; ++i) G[i].clear();
  for (int i = 1; i <= cnt; ++i) G[fa[i]].emplace_back(i);
  dfs(0);
  for (int i = 1; i <= cnt; ++i) {
    int now = 0;
    for (int j = 1; j <= std::min<int>(n, str[i].size()); ++j) {
      if (str[i][j - 1] == s[j]) ++now;
      else break;
    }
    mxpre[i] = now;
  }
  // for (int i = 1; i <= cnt; ++i) std::cerr << str[i] << ' ' << str[nxt[i][0]] << ' ' << str[nxt[i][1]] << '\n';
}

void prework() {
  memset(f, -1, sizeof(f));
  for (int i = 0; i <= cnt; ++i) {
    for (int j = 0; j < 3; ++j) {
      for (int o = 0; o < 2; ++o) {
        for (int c = 0; c < 2; ++c) {
          int id = nxt[i][c];
          int det = 0;
          int j1 = -1;
          int o1 = (o | (str[id].size() == n));
          if (str[id].size() == str[i].size() + 1) {
            j1 = j;
          } else {
            assert(str[id].size() <= str[i].size());
            if (!id) j1 = c;
            else j1 = str[i][str[id].size() - 1] - '0';
          }
          int len = mxpre[id];
          if (len == n) {
            det = n - 1;
          } else {
            int jj = j1;
            if (len < str[id].size()) jj = str[id][len] - '0';
          if (i == 1 && j == 2 && o == 1 && c == 0) std::cerr << "fuckkkkkk " << jj << '\n';
            if (jj == 0) assert(s[len + 1] == '1');
            if (jj == 0) det = 
          }
          trans[i][j][o][c] = {det, id, j1, o1};
          std::cerr << str[i] << ' ' << j << ' ' << o << ' ' << c << " : " << str[id] << ' ' << det << ' ' << j1 << ' ' << o1 << '\n';
        }
      }
    }
  }
}

void bfs() {
  std::queue<std::tuple<int, int, int, int>> q;
  f[0][2][0][0] = 0, q.emplace(0, 2, 0, 0);
  std::tuple<int, int, int, int> to = {-1, -1, -1, -1};
  for (; !q.empty();) {
    int s, u, j, o;
    std::tie(s, u, j, o) = q.front(); q.pop();
    if (s == k && o == 1) {
      to = {s, u, j, o};
      break;
    }
    for (int c = 0; c < 2; ++c) {
      int det, id, j1, o1;
      std::tie(det, id, j1, o1) = trans[u][j][o][c];
      if (s + det <= k && f[s + det][id][j1][o1] == -1) {
        f[s + det][id][j1][o1] = f[s][u][j][o] + 1;
        pre[s + det][id][j1][o1] = {s, u, j, o, c};
      }
    }
  }
  if (std::get<0>(to) == -1) return void(std::cout << "Impossible\n");
  for (; to != std::tuple<int, int, int, int>{0, 2, 0, 0};) {
    int s1, u1, j1, o1;
    std::tie(s1, u1, j1, o1) = to;
    int s, u, j, o, c;
    std::tie(s, u, j, o, c) = pre[s1][u1][j1][o1];
    std::cout << c;
    to = {s, u, j, o};
  }
  std::cout << '\n';
}

void dickdreamer() {
  std::cin >> n >> k >> s;
  s = " " + s, res.clear();
  if (getcnt(s) > k) return void(std::cout << "Impossible\n");
  cnt = 0, getstr(), prework();
  bfs();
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