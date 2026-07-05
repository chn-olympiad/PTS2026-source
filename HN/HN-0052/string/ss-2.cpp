// g++ -std=c++14 -Wall -O2 -fsanitize=address,undefined -o string string.cpp && ./string
#include <bits/stdc++.h>

// #define int int64_t

const int kMaxN = 205, kMaxK = 3e3 + 5, kMaxT = kMaxN * 2;

int cid, n, k;
int mxpre[kMaxT], minpos[kMaxT], id[kMaxT][2];
std::bitset<kMaxK> f[kMaxK][kMaxT][2][2];
std::string s;
std::vector<int> G[kMaxT];

struct SAM {
  int tot = 1, lst = 1, fa[kMaxT], len[kMaxT];
  std::array<int, 2> nxt[kMaxT];
  void init() {
    for (int i = 1; i <= tot; ++i) fa[i] = len[i] = nxt[i][0] = nxt[i][1] = mxpre[i] = minpos[i] = 0, G[i].clear();
    tot = lst = 1;
  }
  void ins(int c, int pos) {
    int cur = ++tot, p = lst;
    len[cur] = len[lst] + 1, minpos[cur] = pos, lst = cur;
    for (; p && !nxt[p][c]; p = fa[p]) nxt[p][c] = cur;
    int q = nxt[p][c];
    if (!p) {
      fa[cur] = 1;
    } else if (len[q] == len[p] + 1) {
      fa[cur] = q;
    } else {
      int nz = ++tot;
      fa[nz] = fa[q], len[nz] = len[p] + 1, nxt[nz] = nxt[q];
      fa[q] = fa[cur] = nz;
      for (; p && nxt[p][c] == q; p = fa[p]) nxt[p][c] = nz;
    }
  }
  void build() {
    for (int i = 2; i <= tot; ++i) G[fa[i]].emplace_back(i);
    for (int i = 1; i <= tot; ++i) {
      for (int c = 0; c < 2; ++c) {
        int j = i;
        for (; j != 1 && !nxt[j][c]; j = fa[j]) {}
        id[i][c] = nxt[j][c];
        std::cerr << len[i] << ' ' << len[id[i][c]] << '\n';
      }
    }
  }
} sam;

void dfs1(int u) {
  if (!minpos[u]) minpos[u] = 1e9;
  for (auto v : G[u]) {
    dfs1(v);
    minpos[u] = std::min(minpos[u], minpos[v]);
  }
}

void dfs2(int u, int now = 0) {
  if (minpos[u] == 1) now = sam.len[u];
  mxpre[u] = now;
  for (auto v : G[u]) {
    dfs2(v, now);
  }
}

void dickdreamer() {
  std::cin >> n >> k >> s;
  s = " " + s;
  sam.init();
  for (int i = n; i; --i) sam.ins(s[i] - '0', i);
  sam.build();
  dfs1(1), dfs2(1);
  f[0][1][0][0] = 1;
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