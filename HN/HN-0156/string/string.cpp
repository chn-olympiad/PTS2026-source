#include <bits/stdc++.h>
using namespace std;

namespace solve1 {
  int n, k;
  string s;
  int al;
  string sx, ans;
  bool check() {
    int c = 0, f = 0;
    for(int i = 0; i < sx.size(); i++) {
      for(int j = i; j < sx.size(); j++) {
        c += (sx.substr(i, j - i + 1) < s);
        f |= (sx.substr(i, j - i + 1) == s);
      }
    }
    return c == k && f;
  }

  void DFS(int x) {
    if(x >= al) return ;
    if(check()) {
      if(al > x) al = x, ans = sx;
    }
    sx += '0';
    DFS(x + 1);
    sx.pop_back();
    sx += '1';
    DFS(x + 1);
    sx.pop_back();
  }

  string solve() {
    al = 16;
    DFS(1);
    return (al == 16? "Impossible" : ans);
  }
}

namespace solve2 {
  int n, k, dp[3030][2], pr[3030][2], pp[3030][2], pl[3030][2];
  string s, ans;

  int get(int l) {
    if(l < n - 1) return l * (l + 1) / 2;
    return (n - 1) * n / 2 + (l - (n - 1)) * (n - 1);
  }

  void gen(int x, int y) {
    if(!x) return ;
    gen(pr[x][y], pp[x][y]);
    for(int i = 1; i <= pl[x][y]; i++) ans += '0';
    ans += '1';
  }

  string solve() {
    ans = "";
    for(int i = 0; i <= k; i++) dp[i][0] = dp[i][1] = 123456;
    dp[0][0] = 0;
    for(int i = 0; i < k; i++) {
      for(int x = 0; x < 2; x++) {
        for(int j = 1; i + get(j) <= k; j++) {
          if(dp[i][x] + j + 1 < dp[i + get(j)][x | (j >= n)]) {
            dp[i + get(j)][x | (j >= n)] = dp[i][x] + j + 1, pr[i + get(j)][x | (j >= n)] = i, pp[i + get(j)][x | (j >= n)] = x, pl[i + get(j)][x | (j >= n)] = j;
          }
        }
      }
    }
    if(dp[k][1] == 123456) return "Impossible";
    gen(k, 1);
    ans.pop_back();
    return ans;
  }
}

int c, t, n, k;
string s;

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin >> c;
  if(1 <= c && c <= 3) {
    for(cin >> t; t--; ) {
      cin >> n >> k;
      cin >> s;
      solve1::n = n, solve1::k = k, solve1::s = s;
      cout << solve1::solve() << '\n';
    }
  }else if(4 <= c <= 6) {
    for(cin >> t; t--; ) {
      cin >> n >> k;
      cin >> s;
      solve2::n = n, solve2::k = k, solve2::s = s;
      cout << solve2::solve() << '\n';
    }
  }else {
    for(cin >> t; t--; ) {
      cin >> n >> k;
      cin >> s;
      solve1::n = n, solve1::k = k, solve1::s = s;
      cout << solve1::solve() << '\n';
    }
  }
  return 0;
}
