#include <bits/stdc++.h>

using namespace std;

const int kMaxN = 8005, kM = 55;

int c, t, n, k, b, f[kMaxN];
string s, ans;
vector<int> p[kMaxN];

int C(string t) {
  int a = 0;
  for (int i = 0; i < t.size(); i++) {
    for (int j = i; j < t.size(); j++) {
      bool b = 1;
      for (int k = 0; k < min((int) s.size(), j - i + 1) && b; k++) {
        if (t[i + k] < s[k]) {
          // cout << i << " " << j << "\n";
          a++, b = 0;
        } else if (t[i + k] > s[k]) {
          b = 0;
        }
      }
      if (b) {
        // if (j - i + 1 < s.size()) {
        //   cout << i << " " << j << "\n";
        // }
        a += j - i + 1 < s.size();
      }
    }
  }
  return a;
}

bool G(string t) {
  for (int i = 0; i < t.size() - s.size() + 1; i++) {
    if (t.substr(i, s.size()) == s) {
      return 1;
    }
  }
  return 0;
}

void S(string t) {
  if (t.size() >= s.size() && G(t)) {
    int o = C(t);
    if (o == k && (!b || t.size() < ans.size())) {
      b = 1;
      ans = t;
      return ;
    }
    if (o > k) {
      return ;
    }
  }
  if (t.size() == 15 || b && t.size() >= ans.size()) {
    return ;
  }
  S(t + '0'), S(t + '1');
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  // s = "0000000";
  // cout << s.size() << "\n";
  // cout << C("0000000") << "\n";
  // cout << C("0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000");
  // string p = "0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
  // cout << (p.size() - 7) * 6 + 20 << "\n";
  // cout << "\n" << (1989 - 27) % 6 << "\n";
  for (int i = 1; i < kMaxN; i++) {
    f[i] = 1e9;
    for (int j = 1, x = 1; i >= x; j++, x += j) {
      if (f[i - x] + 1 + j <= f[i]) {
        f[i] = f[i - x] + 1 + j;
        p[i] = p[i - x], p[i].push_back(j);
      }
    }
  }
  // cout << f[11] << "\n";
  for (cin >> c >> t; t--;) {
    cin >> n >> k >> s;
    if (1 <= c && c <= 3) {
      b = 0;
      S("");
      cout << (b ? ans : "Impossible") << "\n";
    } else {
      int v = n * (n + 1) / 2 - 1;
      if (k < v) {
        cout << "Impossible\n";
      } else {
        cout << s;
        k -= v;
        int a = 1e9, j = 0;
        for (int i = k % (n - 1), o = 0; i < kMaxN && i <= k && o < n; i += n - 1, o++) {
          if (f[i] - o < a) {
            a = f[i] - o, j = i;
          }
        }
        for (; k > j; k -= n - 1) {
          cout << "0";
        }
        for (int i : p[j]) {
          cout << "1";
          for (int k = 0; k < i; k++) {
            cout << "0";
          }
        }
        cout << "\n";
      }
    }
  }
  return 0;
}