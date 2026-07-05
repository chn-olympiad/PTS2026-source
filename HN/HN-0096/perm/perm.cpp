#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {}
vector<int> perm(int n) {
   vector<int> ans(n, -1), vis(n);
   int lst = n;
   for (int i = 1; i < n; i++) {
      int x = query(i, n - 1);
      if (x < lst) ans[i - 1] = lst = x, vis[x] = 1;
      if (!x) break;
   }
   if (lst) ans[n - 1] = 0;
   lst = n;
   for (int i = n - 2; ~i; i--) {
      if (!ans[i + 1]) break;
      int x = query(0, i);
      if (x < lst) ans[i + 1] = lst = x, vis[x] = 1;
   }
   int l = 0, r = n - 1, p = n - 1;
   while (l < r)
      if (ans[l] > ans[r]) {
         l++;
         while (!~ans[l]) {
            while (vis[p]) p--;
            ans[l] = p, vis[p] = 1, l++;
         }
      }
      else {
         r--;
         while (!~ans[r]) {
            while (vis[p]) p--;
            ans[r] = p, vis[p] = 1, r--;
         }
      }
   return ans;
}