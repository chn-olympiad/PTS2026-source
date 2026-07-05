#include <bits/stdc++.h>
using namespace std;
constexpr int N = 209, K = 3009;
int n, k, f[N][K], fr[N][K], len[N][K];
bitset<N * N + K> g[N];
string s;
bool cmin(int &x, int y) {
  if (x > y) return x = y, true;
  return false;
}
signed main() {
  cin.tie(nullptr)->sync_with_stdio(false);
#ifndef LOCAL
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
#endif
  int cc, tt;
  cin >> cc >> tt;
  while (tt--) {
    cin >> n >> k >> s;
    if (4 <= cc && cc <= 6) {
      for (int j = 0; j <= k; ++j) f[0][j] = 0x3f3f3f3f;
      for (int x = n; x <= k; ++x) {
        int t = 0;
        for (int l = 1; l <= x; ++l) t += min(n - 1, x - l + 1);
        if (t > k) break;
        f[0][t] = x, len[0][t] = x;
      }
      for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= k; ++j) f[i][j] = 0x3f3f3f3f;
        for (int x = 1; x <= k; ++x) {
          int t = 0;
          for (int l = 1; l <= x; ++l) t += min(n - 1, x - l + 1);
          if (t > k) break;
          for (int j = t; j <= k; ++j) {
            if (cmin(f[i][j], f[i - 1][j - t] + x + 1)) len[i][j] = x, fr[i][j] = t;
          }
        }
      }
      int ans = 0x3f3f3f3f, p = 0;
      for (int i = 0; i <= n; ++i) if (cmin(ans, f[i][k])) p = i;
      if (ans < 1e9) {
        int q = k;
        string t;
        for (int i = p; ~i; --i) {
          t += string(len[i][q], '0');
          t += '1';
          q = q - fr[i][q];
        }
        reverse(t.begin(), t.end());
        cout << t.substr(1) << '\n';
      }
      else cout << "Impossible\n";
    }
    else if (cc <= 4) {
      bool found = false;
      for (int l = n; l <= 15; ++l) {
        int ans = 0x3f3f3f3f;
        for (int i = 0; i < 1 << l; ++i) {
          bool ok = false;
          for (int j = 0; j < l; ++j) {
            bool yes = true;
            for (int k = 0; k < n; ++k) yes &= (i >> (j + k) & 1) == (s[k] - '0');
            ok |= yes;
          }
          if (!ok) continue;
          // cerr << bitset<2>(i) << '\n';
          int cnt = 0;
          for (int j = 0; j < l; ++j) {
            string t;
            for (int k = j; k < l; ++k) {
              t += char((i >> k & 1) + '0');
              // cerr << t << '\n';
              cnt += t < s;
            }
          }
          // cerr << cnt << '\n';
          if (cnt == k) ans = min(ans, i);
        }
        if (ans != 0x3f3f3f3f) {
          for (int i = 0; i < l; ++i) cout << (ans >> i & 1);
          cout << '\n';
          found = true;
          break;
        }
      }
      if (!found) cout << "Impossible\n";
    }
    else if (7 <= cc && cc <= 9) {
      for (int i = 0; i <= 200; ++i)
        for (int j = g[i][0] = 1; j < N * N + K; ++j) g[i][j] = 0;
      for (int i = n; i <= 200; ++i) {
        int t = 0;
        for (int j = 1; j <= i - n; ++j) t += i - n - j + 1;
        if (t >= N * N + K) break;
        g[i][t] = 1;
      }
      bool found = false;
      for (int i = 1; i <= 200; ++i) {
        for (int j = n; j <= k && j <= i; ++j) {
          int t = 0;
          for (int l = 1; l <= j - n; ++l) t += j - n - l + 1;
          if (t >= N * N + K) break;
          g[i] |= g[i - j] >> t;
          // for (int p = t; p < N * N + K; ++p) g[i][p] |= g[i - j][p - t];
        }
        g[i] |= g[i - 1];
        // for (int p = 0; p < N * N + K; ++p) g[i][p] |= g[i - 1][p];
        int nd = i * (i + 1) / 2 - k;
        if (nd >= 0 && nd < N * N + K && g[i][nd]) {
          cout << i << '\n';
          found = true;
          break;
        }
      }
      if (!found) cout << "Impossible\n";
    }
  }
}