#include "perm.h"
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

tp cs;
map<pair<tp, tp>, tp> q;

void init(int c, int t) {
   cs = c;
   return ;
}

tp ask(tp l, tp r) {
   auto w = make_pair(l, r);
   if (q.count(w)) return q[w];
   return q[w] = query(l, r);
}

std::vector<int> catw(int n) {
   vector<tp> a(n);
   vector<bool> b(n);
   for (tp i = 0; i < n; ++i) a[i] = -1, b[i] = 1;
   tp cur = 1; a[0] = 0, b[0] = 0;
   for (tp i = 1; i < n; ++i) {
      tp nxt = query(0, i);
      if (nxt > cur) a[i] = cur, b[cur] = 0;
      cur = nxt;
   }
   tp p = 0;
   for (tp i = 1; i < n; ++i) {
      if (a[i] != -1) continue;
      while (!b[p]) ++p;
      a[i] = p, ++p;
   }
   return a;
}

std::vector<int> perm(int n) {
   q.clear();
   //if (cs == 9 || cs == 10) return catw(n);
   vector<tp> a(n);
   set<tp> s;
   for (tp i = 0; i < n; ++i) a[i] = -1, s.insert(i);
   tp L = 0, R = n - 1;
   while (L < R) {
      tp mid = L + R >> 1;
      if (ask(L, mid) > 0) R = mid;
      else L = mid + 1;
   }
   a[L] = 0, s.erase(L);

   for (tp p = 1; p < n - 1; ++p) {
      if (ask(L, R) > p) {
         tp x = *s.lower_bound(L);
         a[x] = p, s.erase(x);
      }
      else if (ask(0, R) > p) {
         tp l = 0, r = L - 1;
         while (l < r) {
            tp mid = l + r >> 1;
            if (ask(mid + 1, R) > p) l = mid + 1;
            else r = mid;
         }
         a[l] = p, s.erase(l), L = l;
      }
      else {
         tp l = R + 1, r = n - 1;
         while (l < r) {
            tp mid = l + r >> 1;
            if (ask(L, mid) > p) r = mid;
            else l = mid + 1; 
         }
         a[l] = p, s.erase(l), R = l;
      }
      //cout << L << ' ' << R << "\n";
   }
   for (tp i = 0; i < n; ++i)
      if (a[i] == -1) a[i] = n - 1;
   //for (tp i = 0; i < n; ++i) cout << a[i] << ' ';
   //cout << "\n";
   return a;
}

//Farewell OI, I will run for my own future.