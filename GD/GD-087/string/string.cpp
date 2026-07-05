#include <bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#define debug(...) fprintf(stderr, ##__VA_ARGS__)
#else
#define debug(...) void(0)
#define endl "\n"
#endif
using LL = long long;
constexpr int N = 210, M = 3010;
int cid, n, m, nxt[N];
char s[N];
void build_next() {
  nxt[1] = 0;
  for (int i = 2, j = 0; i <= n; i++) {
    while (j && s[j + 1] != s[i]) j = nxt[j];
    j += s[j + 1] == s[i];
    nxt[i] = j;
  }
}
struct func {
  int k, b;
};
func tr[N][2];
int to[N][2], ed[N];
void build_trans() {/*{{{*/
  auto match = [&](int j, int c) {
    while (j && s[j + 1] != c) j = nxt[j];
    return j + (s[j + 1] == c);
  };
  string self(s + 1, s + n + 1);
  for (int c = 0; c < 2; c++) {
    for (int j = 0; j <= n; j++) {
      int nj = to[j][c] = match(j, c);
      auto &res = tr[j][c] = {0, 0};
      for (int i = 1; i <= j + 1 - nj; i++) {
        string t(s + i, s + j + 1); t.append({(char)c});
        int k = 0;
        while (k < (int)min(t.size(), self.size()) && t[k] == self[k]) ++k;
        if (k == (int)self.size()) {
          res.b += n - 1;
        } else if (k == (int)t.size()) {
#ifdef LOCAL
          assert(false);
#endif
        } else {
          res.b += k;
          if (t[k] < self[k]) res.b += (int)t.size() - k, res.k += 1;
        }
      }
//    debug("tr[%d][%d] = {%d, %d}\n", j, c, tr[j][c].k, tr[j][c].b);
    }
  }
  for (int j = 0; j <= n; j++) {
    string t(s + 1, s + j + 1);
    ed[j] = 0;
    for (int l = 0; l < (int)t.size(); l++) {
      for (int r = l; r < (int)t.size(); r++) {
        if (t.substr(l, r - l + 1) < self) ed[j] += 1;
      }
    }
  }
}/*}}}*/
int calc(string t, bool flg = true) {
  int j = 0, k = 0, b = 0;
  bool flag = false;
  for (char& c : t) {
    if (!flg) c -= '0';
    b += k;
    k += tr[j][c].k, b += tr[j][c].b;
    j = to[j][c];
    flag |= j == n;
    c += '0';
  }
  b += ed[j];
//debug("calc(%s) = %d\n", t.c_str(), flag ? b : -1);
  if (!flag) return -1;
  return b;
}
template <int SZ>
bool solve() {
  if (m >= SZ) return solve<min((int)(SZ * 2), 3010)>();
  static bitset<SZ> bs[3010][N][2];
  auto clear = [&](int i) {
    for (int j = 0; j <= n; j++) bs[i][j][0].reset(), bs[i][j][1].reset();
  };
  int lim = max(n * 2, (int)sqrt(m * 8));
  debug("lim = %d\n", lim);
  for (int len = n; len <= lim; len++) {
    clear(0), bs[0][0][0] = true;
    for (int i = 1; i <= len; i++) {
      clear(i);
      for (int j = 0; j <= n; j++) {
        for (int occ = 0; occ < 2; occ++) {
          for (int c = 0; c < 2; c++) {
            int ext = tr[j][c].b + tr[j][c].k * (len - i);
            bs[i][to[j][c]][occ || to[j][c] == n] |= bs[i - 1][j][occ] << ext;
          }
        }
      }
    }
    for (int fj = 0; fj <= n; fj++) if (ed[fj] <= m && bs[len][fj][true][m - ed[fj]]) {
      int nj = fj, nc = true, nk = m - ed[fj];
      string ans(len, 0);
      for (int i = len; i >= 1; i--) {
        tie(nj, nc, nk) = [&]() {
          for (int j = 0; j <= n; j++) {
            for (int occ = 0; occ < 2; occ++) {
              for (int c = 0; c < 2; c++) {
                int ext = tr[j][c].b + tr[j][c].k * (len - i);
                if (to[j][c] == nj && (occ || to[j][c] == n) == nc && nk >= ext && bs[i - 1][j][occ][nk - ext])
                  return ans[i - 1] = (char)(c + '0'), make_tuple(j, occ, nk - ext);
              }
            }
          }
          assert(false);
        }();
      }
      cout << ans << endl;
      return true;
    }
  }
  return false;
}
bool solve000() {
  static int ws[N];
  for (int i = m; i >= 1; i--) {
    int &w = ws[i] = 0;
    for (int j = 1; j < n && j <= i; j++) w += i - j + 1;
  }
  static pair<int, int> f[M];
  f[0] = {0, 0};
  for (int i = 1; i <= m; i++) {
    f[i].first = 1e9;
    for (int j = 1; j <= m; j++) if (ws[j] <= i && ws[j]) f[i] = min(f[i], make_pair(f[i - ws[j]].first + j + 1, j));
  }
  string t;
  int now = m;
  while (now) {
    t += string(f[now].second, '0');
    t += '1';
    now -= ws[f[now].second];
  }
  t.pop_back();
  cout << t << endl;
  return true;
}
bool bruteforce() {
  for (int len = n; len <= 15; len++) {
    string t(len, 0);
    for (int S = 0; S < 1 << len; S++) {
      for (int i = 0; i < len; i++) t[i] = S >> i & 1;
      if (calc(t) == m) {
        for (int i = 0; i < len; i++) t[i] += '0';
        cout << t << endl;
        return true;
      }
    }
  }
  return false;
}
int mian() {
  cin >> n >> m;
  for (int i = 1; i <= n; i++) cin >> s[i], s[i] -= '0';
  s[n + 1] = -1;
  build_next();
  build_trans();
  if (calc(string(s + 1, s + n + 1)) > m || (n == 1 && s[1] == 0)) return cout << "Impossible" << endl, 0;
  if (bruteforce()) return 0;
  bool flag = false;
  for (int i = 1; i <= n; i++) flag |= s[i] == 1;
  if (!flag && solve000()) return 0;
  if (solve<2>()) return 0;
  cout << "Impossible" << endl;
  return 0;
}
int main() {
#ifndef LOCAL
  cin.tie(nullptr)->sync_with_stdio(false);
#ifndef NF
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
#endif
#endif
  int t;
  cin >> cid >> t;
  while (t--) mian();
  return 0;
}

