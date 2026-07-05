#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

constexpr int N = 200 + 5;


int sub_id, T;

map<string, bool> mp;

string brute_force(int goal, string s) {
  // int lim = 100000;
  queue<string> q;
  q.push(s);
  int n = s.size();
  mp[s] = true;
  while (!q.empty()) {
    auto t = q.front();
    q.pop();
    int sz = static_cast<int>(t.size());
    if (sz > 15) return string();
    int cnt = 0;
    bool flag = false;
    if (sz * (sz + 1) / 2 >= goal) {
      for (int i = 0; i < sz; ++i) {
        int cur = 0;
        for (int j = i; j < sz; ++j, ++cur) {
          if (t[j] < s[cur]) {
            cnt += sz - j;
            if (cnt > goal) {
              flag = true;
            }
            break;
          } else if (t[j] > s[cur] || cur == n - 1) {
            break;
          } else {
            cnt += 1;
            if (cnt > goal) {
              flag = true;
              break;
            }
          }
        }
        if (flag) break;
      }
      if (cnt == goal) return t;
    }
    if (!mp['0' + t]) mp['0' + t] = true, q.push('0' + t);
    if (!mp['1' + t]) mp['1' + t] = true, q.push('1' + t);
    if (!mp[t + '0']) mp[t + '0'] = true, q.push(t + '0');
    if (!mp[t + '1']) mp[t + '1'] = true, q.push(t + '1');
  }
  return string();
}

int n, k;
string s;


void solve_main() {
  map<string, bool>{}.swap(mp);
  cin >> n >> k >> s;

  if (sub_id <= 3) {
    string t = brute_force(k, s);
    if (t.empty()) {
      cout << "Impossible\n";
      return;
    }
    cout << t << '\n';
  } else {
    if (k < n * (n - 1) / 2 - 1) {
      cout << "Impossible\n";
      return;
    }
    // auto calc = [&](int x) -> int {
    //   if (x < n) return x * (x - 1) / 2;
    //   if (x == n) return x * (x - 1) / 2 - 1;
    //   return (x - n + 1) * (n - 1) + (x - 1) * (x - 2) / 2;
    // };
    // for (int i = 0; i < 1000; ++i) {
    //   if (calc(i) == k) {
    //     for (int x = 0; x < i; ++x) cout << '0';
    //     cout << '\n';
    //     return;
    //   }
    // }
    // for (int i = 0; i < 100; ++i) {
    //   for (int j = 0; j < 100; ++j) {
    //     if (calc(i) + calc(j) == k) {
    //       for (int x = 0; x < i; ++x) cout << '0';
    //       cout << '1';
    //       for (int x = 0; x < i; ++x) cout << '0';
    //       cout << '\n';
    //       return;
    //     }
    //   }
    // }
    // string t = brute_force(k, s);
    // if (t.empty()) {
      cout << "Impossible\n";
    //   return;
    // }
    // cout << t << '\n';
  }
}

int main() {
  assert(freopen("string.in", "r", stdin));
  assert(freopen("string.out", "w", stdout));
  cin.tie(nullptr)->sync_with_stdio(false);
  cin >> sub_id >> T;
  while (T--) {
    solve_main();
  }
  return 0;
}