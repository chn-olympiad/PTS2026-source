#include <bits/stdc++.h>
using namespace std;

ifstream inf("string.in");
ofstream ouf("string.out");

const int N = 207, K = 3007;

int cid, T;
int n, k; char str[N];

namespace strbase {
  int kmp[N], Z[N];

  void init() {
    fill(kmp, kmp + n + 1, 0);
    for (int i = 2; i <= n; ++i) {
      int k = kmp[i - 1];
      while (k && str[k + 1] != str[i]) k = kmp[k];
      if (str[k + 1] == str[i]) ++k;
      kmp[i] = k;
    }
    fill(Z, Z + n + 1, 0);
    for (int i = 1; i <= n; ++i) {
      int len = 0;
      while (i + len <= n && str[1 + len] == str[i + len])
        ++len;
      Z[i] = len;
    }
    // for (int i = 1; i <= n; ++i) cerr << Z[i] << " \n"[i == n];
  }
}

namespace bf {
  using strbase::kmp;
  using strbase::Z;

  int calc_to(int box, int ed, int ret) {
    // box è¡¨ç¤ºå½“å‰ kmp è‡ªåŠ¨æœºåŒ¹é…åˆ°çš„ä½ç½®ï¼Œed è¡¨ç¤º <=ed çš„åŽç¼€ä¸ç®—ï¼Œå³åˆ° ed åœæ­¢ï¼Œret è¡¨ç¤ºè¿˜å‰©çš„é•¿åº¦
    // ç‰¹åˆ«çš„ï¼Œéœ€è¦è®¡ç®— box çš„é•¿åº¦ï¼Œå› ä¸ºæ­¤æ—¶å®ƒå·²ç»åŒ¹é…ä¸äº†äº†
    int res = 0;
    for (int st = 1; st <= box - ed; ++st) {
      int lcp = min(box - st + 1, Z[st]);
      // assert(st + lcp - 1 <= box);
      res += min(n - 1, lcp);
      if (lcp < n && str[lcp + 1] == '1') { // æ­¤æ—¶æ‰€æœ‰ä»¥ st ä¸ºèµ·å§‹ï¼Œé•¿åº¦ >lcp çš„å­ä¸²ï¼Œå…¨éƒ¨äº§ç”Ÿè´¡çŒ®
        res += ret + box - st + 1 - lcp;
      }
      // cerr << "*" << res << " " << lcp << endl;
    }
    return res;
  }
  pair<int, int> calc_nxt(int p, int ret, char c) {
    int res = 0;
    if (p == n) res += calc_to(p, kmp[p], ret), p = kmp[p];
    while (p && str[p + 1] != c) res += calc_to(p, kmp[p], ret), p = kmp[p];
    if (str[p + 1] == c) ++p;
    if (p == 0 && str[1] == '1') {
      res += ret;
    }
    return {p, res};
  }

  // int dp[100][N][K][2], bst[100][N][K][2];
  using bits = bitset<3001>;
  bits dp[3001][N][2];

  void print(int i, int j, int k, int b) {
    if (i == 0) return;
    auto nxt = calc_nxt(j, i, '0');
    if (k >= nxt.second && dp[i - 1][nxt.first][b | (nxt.first == n)][k - nxt.second]) {
      ouf << 0;
      print(i - 1, nxt.first, k - nxt.second, b | (nxt.first == n));
    }
    else {
      nxt = calc_nxt(j, i, '1');
      ouf << 1;
      print(i - 1, nxt.first, k - nxt.second, b | (nxt.first == n));
    }
  }

  void main() {
    strbase::init();
    memset(dp, 0, sizeof(dp));
    for (int i = 0; i <= n; ++i) dp[0][i][1][calc_to(i, 0, 0)] = 1;
    int flag = 0;
    for (int len = 1; len < 3001; ++len) {
      for (int i = 0; i <= n; ++i) {
        auto nxt0 = calc_nxt(i, len, '0');
        auto nxt1 = calc_nxt(i, len, '1');
        for (int b : {0, 1}) {
          dp[len][i][b] |= dp[len - 1][nxt0.first][b | (nxt0.first == n)] << nxt0.second;
          dp[len][i][b] |= dp[len - 1][nxt1.first][b | (nxt1.first == n)] << nxt1.second;
        }
      }
      if (dp[len][0][0][k]) {
        flag = 1;
        print(len, 0, k, 0);
        ouf << "\n";
        break;
      }
    }
    if (!flag) {
      ouf << "Impossible\n";
    }
  }
}

namespace work {
  void main() {
    inf >> cid >> T;
    for (int cas = 1; cas <= T; ++cas) {
      // cerr << "case#" << cas << endl;
      inf >> n >> k;
      for (int i = 1; i <= n; ++i) inf >> str[i];
      bf::main();
    }
  }
}

int main() {
  ios::sync_with_stdio(false), inf.tie(nullptr);
  work::main();
  ouf.flush();
  return 0;
}