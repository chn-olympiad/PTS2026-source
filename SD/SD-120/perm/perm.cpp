#include "bits/stdc++.h"
#include "perm.h"

using vi = std::vector<int>;
using pii = std::pair<int, int>;

void init(int c, int t) {
  return;
}

struct icecream {
  int n;
  vi tar;
  std::map<pii, int> rec;

  int icery(int l, int r) {
    if (l == 0 && r == n - 1) return n;
    if (rec.count(pii(l, r)) != 0) return rec[pii(l, r)];
    return rec[pii(l, r)] = query(l, r);
  }

  icecream(int n) : n(n), tar(n, -1) {
    int o = seek_zero();
    vi ord;
    for (int e = 1; o - e >= 0 || o + e < n; e++) {
      if (o - e >= 0) ord.push_back(o - e);
      if (o + e < n) ord.push_back(o + e);
    }
    std::set<int> rem;
    std::set<int> q;
    for (int i = 0; i < n; i++) rem.insert(i);
    for (int i = 1; i < n; i++) q.insert(i);
    rem.erase(o);
    int curmex = 1;
    int l = o;
    int r = o;
    int tl = o;
    int tr = o;
    int place = -1;
    for (auto i : ord) {
      l = std::min(l, i);
      r = std::max(r, i);
      int newmex = icery(l, r);
      if (newmex == curmex) continue;
      tar[i] = curmex++;
      q.erase(tar[i]);
      if (tar[i] == place) place = -1;
      rem.erase(i);
      tl = std::min(tl, i);
      tr = std::max(tr, i);
      int mex = icery(tl, tr);
      if (place != -1) {
        q.erase(place);
        if (i == tl) {
          int loc = *rem.lower_bound(tl);
          rem.erase(loc);
          tar[loc] = place;
        } else {
          int loc = *std::prev(rem.lower_bound(tr));
          rem.erase(loc);
          tar[loc] = place;
        }
      }
      while (q.size() != 0 && *q.begin() < mex) {
        int loc = *rem.lower_bound(tl);
        rem.erase(loc);
        tar[loc] = *q.begin();
        q.erase(q.begin());
      }
      if (q.count(mex) != 0) place = mex;
      else place = -1;
      // assert(curmex == newmex);
      curmex = newmex;
    }
    if (place != -1) {
      // assert(q.count(place) != 0);
      q.erase(place);
      if (tl != 0) {
        int loc = *rem.begin();
        rem.erase(loc);
        tar[loc] = place;
      } else {
        int loc = *rem.rbegin();
        rem.erase(loc);
        tar[loc] = place;
      }
    }
    while (q.size() != 0) {
      int loc = *rem.begin();
      rem.erase(loc);
      tar[loc] = *q.begin();
      q.erase(q.begin());
    }
  }

  // icecream(int n) : n(n), tar(n, -1) {
  //   int o = seek_zero();
  //   int curmex = 1;
  //   int lastupd = 0;
  //   for (int e = 1; o - e >= 0 || o + e < n; e++) {
  //     int l = std::max(0, o - e);
  //     int r = std::min(n - 1, o + e);
  //     int newmex = icery(l, r);
  //     if (newmex == curmex) continue;
  //     if (o - e >= 0 && icery(l, r - 1) != curmex) {
  //       tar[l] = curmex++;
  //       int mex = icery(l, std::min(n - 1, o + lastupd));
  //       int q = l + 1;
  //       while (curmex < mex) {
  //         while (tar[q] != -1) q++;
  //         tar[q++] = curmex++;
  //       }
  //       if (o - e >= 0 && o + e < n) {
  //         for (int i = o + lastupd + 1; i <= r; i++) {
  //           if (icery(l, i) > curmex) {
  //             int mex = icery(l, i);
  //             tar[i] = curmex++;
  //             while (curmex < mex) {
  //               while (tar[q] != -1) q++;
  //               tar[q++] = curmex++;
  //             }
  //           }
  //         }
  //       }
  //     } else {
  //       tar[r] = curmex++;
  //       int mex = icery(std::max(0, o - lastupd), r);
  //       int q = r - 1;
  //       while (curmex < mex) {
  //         while (tar[q] != -1) q--;
  //         tar[q--] = curmex++;
  //       }
  //       if (o - e >= 0 && o + e < n) {
  //         for (int i = o - lastupd - 1; i >= l; i--) {
  //           if (icery(i, r) > curmex) {
  //             int mex = icery(i, r);
  //             tar[i] = curmex++;
  //             // std::cout << i << " " << tar[i] << "\n";
  //             while (curmex < mex) {
  //               while (tar[q] != -1) q--;
  //               tar[q--] = curmex++;
  //             }
  //           }
  //         }
  //       }
  //     }
  //     lastupd = e;
  //     curmex = newmex;
  //   }
  //   complete();
  // }

  void complete() {
    std::set<int> absent;
    for (int i = 0; i < n; i++) absent.insert(i);
    for (auto i : tar) absent.erase(i);
    for (auto& i : tar) {
      if (i != -1) continue;
      i = *absent.begin();
      absent.erase(i);
    }
  }

  int seek_zero() {
    int l = 0;
    int r = n - 1;
    int loc = 0;
    while (l <= r) {
      int mid = (l + r) >> 1;
      if (icery(0, mid) != 0) {
        loc = mid;
        r = mid - 1;
      } else l = mid + 1;
    }
    tar[loc] = 0;
    return loc;
  }
};

vi perm(int n) {
  icecream o(n);
  return o.tar;
}
