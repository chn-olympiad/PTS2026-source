#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int sub = 0;
void init(int c, int t) {
  sub = c;
  return;
}

vector<int> perm(int n) {
  int l = 0, r = n - 1, pos, cur = 0;

  map<pair<int, int>, int> mp;
  vector<int> ans(n, -1);
  auto qry = [&](int l, int r) {
    pair<int, int> x = {l, r};
    if (mp.count(x)) return mp[x];
    return mp[x] = query(l, r);
  };

  if (sub == 9 || sub == 10) {
    pos = l = r = 0;
  } else {
    while (l < r) {
      int mid = l + r >> 1;
      if (qry(0, mid) != 0) r = mid;
      else l = mid + 1;
    }
    pos = l;
  }

  set<int> s;
  for (int i = 1; i < n; i++) s.insert(i);

  vector<pair<int, int>> vec;
  vector<int> L, R;
  ans[pos] = 0;

  while ((l != 0 || r != n - 1) && cur != n - 1) {
    int flag = l == 0 ? 1 : -1;
    if (r == n - 1) flag = 0;
    if (flag == -1) flag = qry(0, r) <= cur + 1;
    if (flag) {
      if (sub == 13 || sub == 14) {
        int lo = r + 1, hi = n - 1;
        while (lo < hi) {
          int mid = lo + hi >> 1;
          if (qry(l, mid) > cur + 1) hi = mid;
          else lo = mid + 1;
        }
        int nr = lo;
        int w = qry(l, lo);
        for (int i = r + 1; i <= nr; i++) 
          L.push_back(i), vec.push_back({cur + 1, i});
        for (int val = cur + 1; val < w; val++) {
          if (L.empty()) break;
          ans[L.back()] = val;
          s.erase(s.find(val));
          L.pop_back();
        }
        cur = w - 1, r = nr;
      }
      for (int nr = r + 1; nr < n; nr++) {
        int w = qry(l, nr);
        if(w > cur + 1) {
          for (int i = r + 1; i <= nr; i++) 
            L.push_back(i), vec.push_back({cur + 1, i});
          for (int val = cur + 1; val < w; val++) {
            if (L.empty()) break;
            ans[L.back()] = val;
            s.erase(s.find(val));
            L.pop_back();
          }
          cur = w - 1, r = nr;
          break;
        }
      }
    } else {
      if (sub == 13 || sub == 14) {
        int lo = 0, hi = l - 1;
        while (lo < hi) {
          int mid = lo + hi + 1 >> 1;
          if (qry(mid, r) > cur + 1) lo = mid;
          else hi = mid - 1;
        }
        int nl = lo;
        int w = qry(lo, r);
        for (int i = l - 1; i >= nl; i--)
          R.push_back(i), vec.push_back({cur + 1, i});
        for (int val = cur + 1; val < w; val++) {
          if (R.empty()) continue;
          ans[R.back()] = val;
          s.erase(s.find(val));
          R.pop_back();
        }
        cur = w - 1, l = nl;
      } else {
        for (int nl = l - 1; ~nl; nl--) {
          int w = qry(nl, r);
          if(w > cur + 1) {
            for (int i = l - 1; i >= nl; i--)
              R.push_back(i), vec.push_back({cur + 1, i});
            for (int val = cur + 1; val < w; val++) {
              if (R.empty()) continue;
              ans[R.back()] = val;
              s.erase(s.find(val));
              R.pop_back();
            }
            cur = w - 1, l = nl;
            break;
          }
        }  
      }
    }
  }

  sort(vec.begin(), vec.end(), [&](pair<int, int> x, pair<int, int> y) {
    return x.first > y.first;
  });

  for (auto &[val, pos] : vec) {
    if (ans[pos] != -1) continue;
    auto it = prev(s.end());
    ans[pos] = *it;
    s.erase(it);
  }

  return ans;
}