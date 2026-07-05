#include "perm.h"

#include <bits/stdc++.h>
using namespace std;

void init(int, int) {
}

vector<int> perm(int n) {
  int last = n;
  vector<int> a(n, -1), b, c;
  for (int i = 0; i < n - 1 && last; i++) {
    int res = query(i + 1, n - 1);
    if (res < last) {
      last = a[i] = res;
      b.push_back(i);
    }
  }
  if (last) a[n - 1] = 0, b.push_back(n - 1);
  last = n;
  for (int i = n - 1; i >= 0 && a[i]; i--) {
    int res = query(0, i - 1);
    if (res < last) {
      last = a[i] = res;
      c.push_back(i);
    }
  }
  c.push_back(find(a.begin(), a.end(), 0) - a.begin());
  // b.insert(b.begin(), -1);
  // c.insert(c.begin(), n);
  // cerr << "test";
  // for (int i = 0; i < n; i++) cerr << a[i] << ' ';
  // cerr << endl;

  vector<int> used(n, 0);
  for (int i = 0; i < n; i++)
    if (a[i] != -1) used[a[i]] = 1;
  vector<int> o;
  for (int i = n - 1; i >= 0; i--)
    if (!used[i]) o.push_back(i);
  int p1 = 0, p2 = 0, p = 0;
  while (p1 != b.size() - 1 && p2 != c.size() - 1) {
    if (a[b[p1]] < a[c[p2]]) {
      for (int i = c[p2 + 1] + 1; i < c[p2]; i++) a[i] = o[p++];
      p2++;
    } else {
      for (int i = b[p1] + 1; i < b[p1 + 1]; i++) a[i] = o[p++];
      p1++;
    }
  }
  while (p2 != c.size() - 1) {
    for (int i = c[p2 + 1] + 1; i < c[p2]; i++) a[i] = o[p++];
    p2++;
  }
  while (p1 != b.size() - 1) {
    for (int i = b[p1] + 1; i < b[p1 + 1]; i++) a[i] = o[p++];
    p1++;
  }

  return a;
}

// 915