#include <bits/stdc++.h>
using namespace std;

int n, m;
string str;

int cal(string s) {
  int res = 0;
  for (int i = 0; i < s.size(); i++) {
    string t = "";
    for (int j = i; j < s.size(); j++) {
      t += s[j];
      if (t < str) {
        ++res;
      }
    }
  }
  return res;
}

namespace sub1 {

int lim;
string ans;

bool check(string s) {
  if (cal(s) != m) {
    return 0;
  }
  for (int i = 0; i <= s.size() - n; i++) {
    for (int j = 0; j < n; j++) {
      if (s[i + j] != str[j]) {
        break;
      }
      if (j == n - 1) {
        return 1;
      }
    }
  }
  return 0;
}

bool dfs(int x, string s) {
  if (x == lim + 1) {
    if (check(s)) {
      ans = s;
      return 1;
    }
    return 0;
  }
  return dfs(x + 1, s + "0") || dfs(x + 1, s + "1");
}

void sol() {
  for (lim = n; lim <= 15; lim++) {
    if (dfs(1, "")) {
      cout << ans;
      return;
    }
  }
  cout << "Impossible";
  return;
}

}

namespace sub2 {

const int M = 3000;
const int INF = 1e9;
int f[M + 1][3];

void print(int x) {
  for (int i = 1; i <= f[x][1]; i++) {
    cout << "0";
  }
  if (x == f[x][2]) {
    return;
  }
  cout << "1";
  print(x - f[x][2]);
  return;
}

void sol() {
  for (int i = 1; i <= m; i++) {
    f[i][0] = INF;
  }
  for (int i = 1, j = 1; j <= m; j += ++i < n ? i : n - 1) {
    for (int k = 0; k < m - j; k++) {
      if (f[k][0] + 1 + i < f[k + j][0]) {
        f[k + j][0] = f[k][0] + 1 + i;
        f[k + j][1] = i;
        f[k + j][2] = j;
      }
    }
  }
  for (int i = n, j = n - 1 + (n - 1) * n / 2; j <= m; i++, j += n - 1) {
    if (f[m - j][0] + 1 + i < f[m][0]) {
      f[m][0] = f[m - j][0] + 1 + i;
      f[m][1] = i;
      f[m][2] = j;
    }
  }
  if (f[m][0] != INF) {
    print(m);
  }
  else {
    cout << "Impossible";
  }
  return;
}

}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0);
  int _c, _t;
  cin >> _c >> _t;
  while (_t--) {
    cin >> n >> m >> str;
    if (str == "0" && m || cal(str) > m) {
      cout << "Impossible\n";
      continue;
    }
    if (_c <= 3) {
      sub1::sol();
    }
    else {
      sub2::sol();
    }
    cout << "\n";
  }
  return 0;
}