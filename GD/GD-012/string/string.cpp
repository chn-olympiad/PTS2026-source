#include <bits/stdc++.h>
using namespace std;

const int MXN = 205;
const int MXK = 3005;
const string IMP = "Impossible";
int N, K;
char str[MXN];

namespace BF {

const int MXN = 15;

void work() {
  int S(0);
  for (int i(0); i != N; ++i) S = (S << 1) + (str[i] - '0');
  for (int len(N); len <= MXN; ++len) {
//  cerr << len << endl;
    for (int s(0); s != (1 << len); ++s) {
      bool app(false);
      for (int i(0); i <= len - N; ++i)
        app = (app || ((s >> i) & ((1 << N) - 1)) == S);
      if (!app) continue;
      int cnt(0);
      for (int l(0); l != len; ++l)
        for (int k(1); l + k <= len; ++k) {
          int t((s >> l) & ((1 << k) - 1));
          if (k < N) cnt += (t << (N - k)) <= S;
          else cnt += t < (S << (k - N));
        }
      if (cnt == K) {
        for (int i(len - 1); ~i; --i) {
          cout << ((s >> i) & 1);
        }
        cout << '\n';
        return;
      }
    }
  }
  cout << IMP << '\n';
}

} // namespace BF

namespace PA {

const int MXN = 85;
const int MXK = 2005;
int C0, C1, curt;
struct Data {
  int tim, fir, len;
  int p0, p1, p2, p3;
} st[MXN][MXN][MXK][2];

void work() {
  C0 = find(str, str + N, '1') - str, C1 = N - C0;
  st[0][0][0][0].tim = ++curt;
  queue<array<int, 4>> que;
  que.push({0, 0, 0, 0});
  while (!que.empty()) {
    auto [c0, c1, k, ap] = que.front();
    que.pop();
    if (k == K && ap) {
      while (st[c0][c1][k][ap].len) {
        auto &d = st[c0][c1][k][ap];
        cout << d.fir;
        tie(c0, c1, k, ap) = make_tuple(d.p0, d.p1, d.p2, d.p3);
      }
      cout << endl;
      return;
    }
    int l(st[c0][c1][k][ap].len);
    auto expand = [&](int n0, int n1, int nk, int nap, int f) {
      n0 = min(n0, C0 + 1);
      n1 = min(n1, C1);
      if (n0 >= C0 && n1 >= C1) nap = true;
      if (n0 > C0) nk += (!C1 ? C0 - 1 : l + 1);
      else if (n0 < C0) nk += n0;
      else {
//      assert(n0 == C0);
        if (n1 < C1) nk += l + 1;
        else nk += max(0, C0 + C1 - 1);
      }
      if (nk > K) return;
      if (st[n0][n1][nk][nap].tim != curt) {
        auto &d = st[n0][n1][nk][nap];
        d.tim = curt, d.fir = f, d.len = l + 1;
        d.p0 = c0, d.p1 = c1, d.p2 = k, d.p3 = ap;
        que.push({n0, n1, nk, nap});
      }//lse assert(st[n0][n1][nk][nap].len <= l + 1);
    };
    expand(c0 + 1, c1, k, ap, 0);
    if (c0) expand(0, 1, k, ap, 1);
    else expand(0, c1 + 1, k, ap, 1);
  }
  cout << IMP << '\n';
}

} // namespace PA

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin.tie(nullptr)->sync_with_stdio(false);
  int dataid(0), T(0);
  for (cin >> dataid >> T; T--;) {
    cin >> N >> K >> str;
    if (dataid >= 1 && dataid <= 3) BF::work();
    else if (dataid >= 4 && dataid <= 12) PA::work();
    else cout << IMP << '\n';
  }
  return 0;
}
