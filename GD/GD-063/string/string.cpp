#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using u64 = unsigned long long;
using u32 = unsigned;

#define rep(i, n) for (int i = 0; i < n; ++i)
#define rep1(i, n) for (int i = 1; i < n; ++i)
#define rep1n(i, n) for (int i = 1; i <= n; ++i)
#define repr(i, n) for (int i = ((n)-1); i >= 0; --i)
#define sz(v) (int)v.size()
#define ALL(v) v.begin(), v.end()
#define pb push_back
#define ins insert
using vi = vector<int>;
using vl = vector<ll>;
using str = string;

constexpr int N = 205;

int c;
int n, k;
str s;

tuple<int, int, int> dt[N][2];
int f[55][70][2005][2];
tuple<int, int, int, int, int> ff[55][70][2005][2], sta;
queue<tuple<int, int, int, int, int>> q;

void solve() {
  cin >> n >> k;
  cin >> s;
  if (1 <= c && c <= 3) {
    for (int len = 1; len <= 15; len++) {
      rep(S, 1 << 15) {
        int cnt = 0;
        str t(len, '0');
        rep(i, len) t[i] = (S >> i & 1 ? '1' : '0');
        // str t = "01000000111111011111101110111111111111110111111110101111011110";
        // len = sz(t);
        if (t.find(s) == t.npos) continue;
        rep(l, len) {
          str now = "";
          for (int r = l; r < len; r++) {
            now += t[r];
            if (now < s) ++cnt;
          }
        }
        if (cnt == k) {
          cout << t << '\n';
          return;
        }
      }
    }
    cout << "Impossible\n";
    return;
  } else if (4 <= c && c <= 6) {
    if (n == 1) {
      cout << "Impossible\n";
      return;
    }
    vi f(1, 0);
    while (f.back() <= k) {
      int z = sz(f);
      f.pb(f.back() + min(z, n - 1));
    }
    if (sz(f) < n + 1 || f[n] > k) {
      cout << "Impossible\n";
      return;
    }
    vi g(k + 1, 1e8), h(k + 1, 0);
    g[0] = 0;
    for (int i = 1; i <= k; i++) {
      for (int j = 1; j < sz(f) && f[j] <= i; ++j) {
        int now = g[i - f[j]] + j + 1;
        if (now <= g[i]) g[i] = now, h[i] = j;
      }
    }
    int ans = 1e8, fi = 0;
    for (int i = n; i < sz(f) && f[i] <= k; i++) {
      int now = i + 1 + g[k - f[i]];
      if (now <= ans) ans = now, fi = i;
    }
    str s = "";
    rep(i, fi) s += '0';
    int nk = k - f[fi];
    while (nk) {
      int nxt = h[nk];
      s += '1';
      rep(i, nxt) s += '0';
      nk -= f[nxt];
    }
    cout << s << '\n';
    // cerr << sz(s) << '\n';
  } else {
    auto sss = s;
    s += '0' - 1;
    for (int b = 0; b <= n; b++) {
      for (auto c : {'0', '1'}) {
        str t = s.substr(0, b) + c;
        int nb = sz(t);
        while (t.substr(sz(t) - nb) != s.substr(0, nb)) --nb;
        int al = 0;
        for (int i = 0; i < sz(t) - nb; i++) {
          if (t.substr(i) < sss) ++al;
        }
        int as = 0;
        for (int i = 0; i < sz(t); i++)
          if (t.substr(i) < sss) ++as;
        dt[b][c - '0'] = {nb, al, as};
      }
    }
    memset(f, 0, sizeof f);
    f[0][0][0][0] = 0;

    while (!q.empty()) q.pop();
    q.push({0, 0, 0, 0, 0});
    while (!q.empty()) {
      auto zzz = q.front();
      auto i = get<0>(zzz);
      auto l = get<1>(zzz);
      auto j = get<2>(zzz);
      auto st = get<3>(zzz);
      auto val = get<4>(zzz);
      q.pop();
      if (val > f[i][l][j][st]) continue;
      for (auto c : {0, 1}) {
        auto D = dt[i][c];
        int ni = get<0>(D), nl = l + get<1>(D), nj = j + get<2>(D) + l, nst = st | (ni == n);
        if (nj > k) continue;
        if ((ni + nl + nj + nst && !f[ni][nl][nj][nst]) || f[ni][nl][nj][nst] > val + 1) {
          f[ni][nl][nj][nst] = val + 1;
          ff[ni][nl][nj][nst] = {i, l, j, st, c};
          q.emplace(ni, nl, nj, nst, val + 1);
        }
      }
    }
    int ans = 0x3f3f3f3f;
    for (int i = 0; i <= n; i++)
      for (int j = 0; j < 70; j++)
        if (f[i][j][k][1]) ans = min(ans, f[i][j][k][1]), sta = {i, j, k, 1, 0};
    cerr << ans << '\n';
    if (ans == 0x3f3f3f3f) {
      cout << "Impossible\n";
      return;
    }
    {
      auto i = get<0>(sta);
      auto l = get<1>(sta);
      auto j = get<2>(sta);
      auto st = get<3>(sta);
      str gg = "";
      while (true) {
        if (i + l + j == 0) break;
        auto zzz = ff[i][l][j][st];
        gg += get<4>(zzz) + '0';
        i = get<0>(zzz);
        l = get<1>(zzz);
        j = get<2>(zzz);
        st = get<3>(zzz);
      }
      reverse(ALL(gg));
//      assert(sz(gg) == ans);
      cout << gg << '\n';
    }
  }
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(false);
  cin.tie(0);

  int t;
  cin >> c >> t;
  while (t--) {
    solve();
  }

  return 0;
}
