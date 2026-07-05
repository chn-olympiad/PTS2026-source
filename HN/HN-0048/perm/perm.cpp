#include <iostream>
#include "perm.h"
#include <vector> 

using namespace std;

void init (int c, int t) {
}

const int kN = 3e4 + 5; 

int pos[kN]; 

vector<int> perm (int n) {
  int now = n;
  vector<int> ans(n, -1);
  for (int i = 0; i < n; ++i) {
    int q = query(i + 1, n - 1);
    if (!q) {
      ans[i] = 0;
      now = query(0, i);
      int t = n - 1; 
      for (int j = i + 1; j < n - 1; ++j) {
        int q = query(0, j);
        if (q != now) {
          ans[j] = now;
          now = q; 
        }
      }
      ans[n - 1] = now;
      break;
    }
    else if (q != now) {
      ans[i] = q;
      now = q;
    }
  }
  for (int i = 0; i < n; ++i) {
    pos[i] = -1;
  }
  for (int i = 0; i < n; ++i) {
    if (ans[i] != -1) {
      pos[ans[i]] = i;
    }
  }
  vector<int> free;
  int l = pos[0], r = l;
  for (int i = 1; i < n; ++i) {
    int p = pos[i];
    if (p != -1) {
      if (p < l) {
        while (true) {
          --l;
          if (l == p) break;
          free.push_back(l);
        }
      }
      else {
        while (true) {
          ++r;
          if (r == p) break;
          free.push_back(r);
        }
      }
    }
    else {
      ans[free.back()] = i;
      free.pop_back();
    }
  }
  return ans;
}