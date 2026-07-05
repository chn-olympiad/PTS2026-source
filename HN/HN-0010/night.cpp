#include <bits/stdc++.h>
using namespace std;
using tp = int;
using ll = long long int;
constexpr ll INF = 1e18;
#define FULL(v) begin(v), end(v)
#define ALL(v, l, r) begin(v) + l, begin(v) + r + 1

template <typename T>
bool ckmax(T &x, T y) {
   if (y > x) return x = y, 1;
   return 0;
}
template <typename T>
bool ckmin(T &x, T y) {
   if (y < x) return x = y, 1;
   return 0;
}

constexpr tp mod = 998244353;
tp norm(tp x) { return x + (x < 0) * mod - (x >= mod) * mod; }
void add(tp &x, tp y) { x = norm(x + y); }
tp pow(tp x, tp y) {
   tp z = 1;
   for (; y; x = 1ll * x * x % mod, y >>= 1)
      if (y & 1) z = 1ll * z * x % mod;
   return z;
}

constexpr tp N = 255;
int n, m;
array<tp, N> a, b;

bool opr(tp s) {
   deque<tp> q;
   for (tp i = 1; i <= n; ++i) q.push_back(a[i]);
   for (tp i = 0; i < n - m; ++i) {
      tp o = (s >> i) & 1;
      if (o == 0) {
         tp x = q.front(); q.pop_front();
         tp y = q.front(); q.pop_front();
         q.push_back(x ^ y);
      }
      else {
         tp x = q.back(); q.pop_back();
         tp y = q.back(); q.pop_back();
         q.push_front(x ^ y);
      }
   }
   for (tp i = 1; i <= m; ++i) {
      if (b[i] != q.front()) return 0;
      q.pop_front();
   }
   return 1;
}

tp WORK(tp c) {
   cin >> n >> m;
   tp sa = 0, sb = 0;
   for (tp i = 1; i <= n; ++i) cin >> a[i], sa ^= a[i];
   for (tp i = 1; i <= m; ++i) cin >> b[i], sb ^= b[i];
   if (c == 3) {
      if (sa == sb) {
         cout << "Yes\n";
         for (tp i = 1; i <= n - m; ++i) cout << "1 ";
         cout << "\n";
      }
      else cout << "No\n";
      return 0;
   }
   tp t = (1 << n - m) - 1;
   for (tp s = t; s >= 0; --s) {
      if (opr(s)) {
         cout << "Yes\n";
         for (tp i = 0; i < n - m; ++i) cout << ((s >> i) & 1) + 1 << ' ';
         cout << "\n"; return 0;
      }
   }
   cout << "No\n";
   return 0;
}

int main() {
   freopen("night.in", "r", stdin), freopen("night.out", "w", stdout);
   ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
   tp c, t = 1; cin >> c >> t;
   while (t--) WORK(c);
   return 0;
}