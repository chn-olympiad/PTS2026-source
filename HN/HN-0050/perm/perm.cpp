#include "perm.h"
#include <iostream>
#include <vector>

using namespace std;

void init(int tid, int tt) {
  return;
}
vector<int> perm(int n) {
  vector<int> a(n, -1);
  vector<bool> b(n, 0);
  int i = 0;
  for (int p = n; i < n; ++i) {
    int v = (i == n - 1 ? 0 : query(i + 1, n - 1));
    if (v < p) {
      a[i] = v, p = v, b[v] = 1;
    }
    if (!v) {
      break;
    }
  }
  for (int j = n - 1, p = n; j > i; --j) {
    int v = query(0, j - 1);
    if (v < p) {
      a[j] = v, p = v, b[v] = 1;
    }
  }
  // for (int i = 0; i < n; ++i) {
  //   cerr << a[i] << ' ';
  // }
  // cerr << endl;
  // for (int i = 0; i < n; ++i) {
  //   cerr << b[i] << ' ';
  // }
  // cerr << endl;
  for (int k = n - 1, p = 0, q = n - 1; k >= 0; --k) {
    for (; p < n && a[p] != -1; ++p) {
    }
    for (; q >= 0 && a[q] != -1; --q) {
    }
    if (b[k]) {
      continue;
    }
    if (a[p - 1] < a[q + 1]) {
      a[q] = k;
    } else {
      a[p] = k;
    }
  }
  return a;
}
