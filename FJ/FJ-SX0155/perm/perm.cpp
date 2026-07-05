#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
  std::vector<int> Ans, idr;
  for(int i = 0; i < n; ++i) Ans.push_back(0);
  int l = 0, r = n, mid;
  while(l < r) {
    mid = l + r >> 1;
    if(query(0, mid) == 0) l = mid + 1;
    else r = mid;
  }
  r = l;
  int Ask = 1, pos = 0, zro = l;
  while(Ask < n) {
    if(pos != 0) {
      int val = query(l, r);
      if(val != Ask && pos == 1) {
        Ans[idr.back()] = Ask;
        pos = 0, idr.pop_back(), ++Ask;
        continue;
      }
      if(val != Ask) {
        for(int i = Ask; i < val; ++i) Ans[idr.back()] = i, idr.pop_back(), --pos;
        Ask = val;
      }
    }
    if(Ask >= n) break;
    int base = 1;
    if(query(0, r) != Ask) {
      while(query(std::max(l - base, 0), r) == Ask) base *= 2;
      if(base == 1) {
        Ans[l - 1] = Ask++, --l;
      } else {
        base /= 2;
        int L = l - base;
        while(L - base >= 0 && base >= 1) {
          if(query(L - base, r) == Ask) L -= base;
          base /= 2;
        }
        Ans[L - 1] = Ask++, pos += l - L;
        for(int i = L; i < l; ++i) idr.push_back(i);
        l = L - 1;
      }
    } else {
      while(query(l, std::min(r + base, n - 1)) == Ask) base *= 2;
      if(base == 1) {
        Ans[r + 1] = Ask++, ++r;
      } else {
        base /= 2;
        int R = r + base;
        while(R + base < n && base >= 1) {
          if(query(l, R + base) == Ask) R += base;
          base /= 2;
        }
        Ans[R + 1] = Ask++, pos += R - r;
        for(int i = r + 1; i <= R; ++i) idr.push_back(i);
        r = R + 1;
      }
    }
  }
  return Ans;
}
