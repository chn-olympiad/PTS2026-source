#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;
using LL = long long;
using PII = pair<int, int>;
constexpr int kV = 2e3 + 1;

int Tc, T, n, k;
string S;

void Brute() {
  int x = 0, y = 0;
  for (int i = 0; i < n; i++) {
    bool o = S[i] - '0';
    x = x << 1 | o, y |= o << i;
  }
  // cout << x << ' ';
  for (int len = n; len <= 15; len++)
    for (int s = 0; s < 1 << len; s++) {
    // int len = 6, s = 14;
      bool tag = 0;
      for (int i = 0; i <= len - n; i++) {
        tag |= (s >> i & ((1 << n) - 1)) == y;
      }
      if (!tag)  continue;
      // cout << tag << '\n';

      int cnt = 0;
      for (int i = 0; i < len; i++) {
        int t = 0, tmp = x, rec = 0;
        for (int j = i; j < len; j++) {
          bool o = s >> j & 1;
          if (j - i + 1 <= n)
            t |= o << n - (j - i + 1);
          else
            t = t << 1 | o, tmp <<= 1;
          if (t >= tmp + (j - i + 1 < n))
            break;
          rec++;
        }
        cnt += rec;
        if (cnt > k) break;
      }
      if (cnt == k) {
        for (int i = 0; i < len; i++)
          cout << (s >> i & 1);
        return cout << '\n', void();
      }
    }
  cout << "Impossible\n";
}

int f[kV];
struct Transform {
  int u, len, cnt;
} ts[kV];
void Zero() {
  if (n == 1) {
    cout << (k == 0 ? "0" : "Impossible") << '\n';
    return; 
  }
  for (int i = 0; i <= k; i++)
    f[i] = 1e9, ts[i] = {0, 0, 0};
  int st = n * (n + 1) / 2 - 1;
  for (int i = n; st <= k; st += n - 1, i++)
    f[st] = i, ts[st] = {0, i, 1};

  for (int i = 1, cnt = 0; ; i++) {
    cnt += min(i, n - 1);
    if (cnt > k)  break;
    for (int j = 1; j * cnt <= k; j++)
      for (int w = 0; w + j * cnt <= k; w++) {
        int v = w + j * cnt;
        if (f[v] > f[w] + j * (i + 1))
          f[v] = f[w] + j * (i + 1), ts[v] = {w, i, j};
      }
  }
  if (f[k] == 1e9)
    return cout << "Impossible\n", void();
  string ans = "";
  for (; k > 0; ) {
    for (int i = 1; i <= ts[k].cnt; i++)
      ans += string(ts[k].len, '0') + '1';
    k = ts[k].u;
  }
  assert(!ans.empty());
  ans.pop_back();
  cout << ans << '\n';
}

void Solve() { 
  if (Tc <= 3)
    return Brute();
  if (S.find('1') == string::npos)
    return Zero();
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  for (cin >> Tc >> T; T--;) {
    cin >> n >> k >> S;
    Solve();
  }
  return 0;
}