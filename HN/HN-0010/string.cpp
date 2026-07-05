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

constexpr tp N = 505;
tp n, k;
array<tp, N> a, b;

bool check(tp m, tp s) {
   tp ret = 0;
   for (tp i = 1; i <= m; ++i) b[i] = (s >> i - 1) & 1;
   for (tp l = 1; l + n - 1 <= m; ++l) {
      tp j = l; bool f = 1;
      for (tp i = 1; i <= n; ++i, ++j) 
         if (a[i] != b[j]) { f = 0; break; }
      if (f) { ret = 1; break; }
   }
   if (ret == 0) return 0;
   ret = 0;
   for (tp l = 1; l <= m; ++l) {
      for (tp r = l; r <= m; ++r) {
         if (b[r] < a[r - l + 1]) { ret += m - r + 1; break; }
         if (b[r] > a[r - l + 1]) break;
         if (r - l + 1 < n) ret++;
      }
   }
   return ret == k;
}

#define QWQ return cout << "Impossible\n", 0

tp WORK() {
   cin >> n >> k;
   bool flag = 1;
   for (tp i = 1; i <= n; ++i) {
      char c; cin >> c, a[i] = c - '0', flag &= (a[i] == 0);
   }
   for (tp m = n; m <= 15; ++m) {
         for (tp s = 0; s < 1 << m; ++s)
            if (check(m, s)) {
               //cout << m << ' ';
               for (tp i = 0; i < m; ++i) cout << ((s >> i) & 1);
               return cout << "\n", 0;
            }
      }
   QWQ;
   return 0;
}

int main() {
   freopen("string.in", "r", stdin), freopen("string.out", "w", stdout);
   ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
   tp c, t = 1; cin >> c >> t;
   while (t--) WORK();
   return 0;
}