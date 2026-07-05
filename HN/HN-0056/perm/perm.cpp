#include <algorithm>
#include "perm.h"
#include <set>
#include <iostream>
using namespace std;
using pii = pair <int, int>;
int C, T;
void init(int c, int t) {
  C = c; T = t;
}
int a[30010];

int lst = 0, i0;
struct E {
  int v, l, r;
  bool operator < (const E &_) const {
    return v > _.v;
  }
};
vector <E> p;
set <int> s;
std::vector<int> perm(int n) {
  a[0] = 1e9;
  p.clear (); s.clear (); lst = 0;
  for (int i = 0; i < n; i++) s.insert (i);
  fill (a + 1, a + n + 1, 0);

  for (int i = 1; i < n; i++) {
    int x = query (i, n - 1);
    if (x < a[lst]) {
      a[i] = x;
      s.erase (x);
      p.push_back ({a[lst], lst + 1, i - 1});
      lst = i;
      if (!x) {i0 = i; break;}
    }
  }
  a[lst = n + 1] = 1e9; 
  for (int i = n; i > i0; i--) {
    int x = query (0, i - 2);
    if (x < a[lst]) {
      a[i] = x;
      s.erase (x);
      p.push_back ({a[lst], i + 1, lst - 1});
      lst = i;
    }
  }
  p.push_back ({a[lst], i0 + 1, lst - 1});
  
  sort (p.begin (), p.end ());
  
  for (int i = 0; i < p.size (); i++) {
    for (int j = p[i].l; j <= p[i].r; j++) {
      a[j] = *s.rbegin ();
      s.erase (a[j]);
    }
  }
  vector <int> res;
  for (int i = 1; i <= n; i++) res.push_back (a[i]);
  return res;
}