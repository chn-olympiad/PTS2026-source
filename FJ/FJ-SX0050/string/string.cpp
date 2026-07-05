#include <bits/stdc++.h>

using namespace std;

namespace Farewell {

constexpr int N = 5e2 + 5, K = 3e3 + 5;
constexpr char NoSol[] = "Impossible";

int c, T, n, k;
char s[N];

namespace A {

constexpr int Lim = 15, Ls = Lim + 5;

char t[Ls];
int cnt;

bool dfs(int len, int now) {
  if (now > len) return cnt == k && string(t + 1).find(s + 1, 0, n) != string::npos;
  for (t[now] = '0'; t[now] <= '1'; ++t[now]) {
    int dlt = 0;
    for (int i = now; i; --i)
      dlt += string(t + i, now - i + 1) < string(s + 1);
    cnt += dlt;
    if (dfs(len, now + 1)) return true;
    cnt -= dlt;
  }
  return false;
}

bool solve() {
  for (int len = n; len <= Lim; ++len)
    if (cnt = 0, dfs(len, 1)) {
      for (int i = 1; i <= len; ++i) cout << t[i];
      return true;
    }
  return false;
}

}

void repeat(char ch, int x) {
  for (int i = 0; i < x; ++i) cout << ch;
}

namespace B {

int dp[K], prv[K];

bool solve() {
  if (n == 1) return false;
  int kmin = n * (n + 1) / 2 - 1;
  if (k < kmin) return false;
  k -= kmin;
  repeat('0', n);
  for (int i = 1; i <= k; ++i) {
    dp[i] = 2 * i;
    prv[i] = 1;
    for (int len = 1, dlt = 1; dlt <= i; dlt += std::min(++len, n - 1)) {
      int v = dp[i - dlt] + len + 1;
      if (v < dp[i]) {
        dp[i] = v;
        prv[i] = len;
      }
    }
  }
  int min_cc = 0, mnv = dp[k];
  for (int kk = k, cc = 0; kk >= 0; ++cc, kk -= n - 1) {
    auto nv = dp[kk] + cc;
    if (nv < mnv) {
      mnv = nv;
      min_cc = cc;
    }
  }
  repeat('0', min_cc);
  k -= (n - 1) * min_cc;
  while (k) {
    cout << '1';
    auto p = prv[k];
    repeat('0', p);
    k -= (p < n ? p * (p + 1) / 2 : n * (n - 1) / 2 + (n - 1) * (p - n + 1));
  }
  return true;
}

}

namespace C {

int dp[K * K], prv[K * K];

bool solve() {
  int kmin = n * (n + 1) / 2 - 1;
  if (k < kmin) return false;
  for (int i = 1; i <= 300000; ++i) {
    dp[i] = i * n - 1;
    prv[i] = 0;
    for (int j = 0, dlt = 1; dlt <= i; dlt += ++j + 1) {
      auto nv = dp[i - dlt] + (i != dlt) + n + j;
      if (nv < dp[i]) {
        dp[i] = nv;
        prv[i] = j;
      }
    }
  }
  for (int m = n, lb = kmin; lb <= k; ++m, lb += n - (n != 1)) {
    int tar = m * (m + 1) / 2 - k;
    if (tar > 300000) break;
    if (dp[tar] > m) continue;
    int nl = 0;
    while (tar) {
      auto p = prv[tar];
      if (nl) cout << '0', ++nl;
      repeat('1', n + p);
      nl += n + p;
      tar -= (p + 1) * (p + 2) / 2;
    }
    repeat('0', m - nl);
    return true;
  }
  return false;
}

}

int my_main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);

  cin.tie(nullptr);
  cin.sync_with_stdio(false);
  cin >> c >> T;
  while (T--) {
    cin >> n >> k >> (s + 1);
    if (!(c <= 3 ? A::solve() : c <= 6 ? B::solve() : c <= 9 ? C::solve() : A::solve())) cout << NoSol;
    cout << '\n';
  }

  return 0;
}

}  // namespace Farewell.

int main() { return Farewell::my_main(); }
