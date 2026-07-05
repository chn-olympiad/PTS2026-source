#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define LJY main
#define within :
#define For(i, j, k) for(int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for(int i = (j); i >= (k); i--)
typedef long long ll;
const int N = 3e4 + 5;
void init(int c, int t) {}
namespace {
map<pair<int, int>, int> mp;
int Query(int l, int r) {
  l--, r--; // cerr << l << ' ' << r << endl;
  if(l > r) return 0;
  if(mp.count({l, r})) return mp[{l, r}];
  return mp[{l, r}] = query(l, r);
}
}
vector<int> perm(int n) {
  vector<int> a(n + 2), vis(n); mp.clear();
  a[0] = a[n + 1] = n + 1; a[1] = Query(2, n), a[n] = Query(1, n - 1); vis[a[1]] = vis[a[n]] = 1;
  int l = 2, r = n - 1, lst = (a[1] < a[n] ? a[n] : a[1]), j = n - 1; vector<int> lis;
  while(l <= r) {
    if(a[r + 1] > a[l - 1]) {
      int p = Query(l - 1, r - 1);
      if(p != lst) {a[r] = p, vis[a[r]] = 1, lst = max(a[l - 1], a[r]);}
      else {while(vis[j]) j--; a[r] = j--; vis[a[r]] = 1;} r--;
    } else {
      int p = Query(l + 1, r + 1);
      if(p != lst) a[l] = p, vis[a[l]] = 1, lst = max(a[l], a[r + 1]);
      else {while(vis[j]) j--; a[l] = j--; vis[a[l]] = 1;} l++;
    }
    // cerr << "$ " << l << ' ' << r << endl;
    // For(i, 1, n) cerr << a[i] << ' '; cerr << endl;
  } vector<int> ans(n);
    // For(i, 1, n) cerr << a[i] << ' '; cerr << endl;
  For(i, 0, n - 1) ans[i] = a[i + 1]; return ans;
}