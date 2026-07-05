#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {

}

const int kN = 3e4 + 5;
int pre[kN], suf[kN];
int a[kN];
bool used[kN];

vector<int> perm(int n) {
  fill_n(a, n + 3, 0);
  fill_n(pre, n + 3, 0);
  fill_n(suf, n + 3, 0);
  fill_n(used, n + 3, 0);
  int p = 1;
  pre[0] = suf[n + 1] = n + 3;
  for(int i = n; i > 1; i--) {
    suf[i] = query(0, i - 2);
    if(!suf[i]) { p = i; break; }
  }
  for(int i = 1; i < p; i++) {
    pre[i] = query(i, n - 1);
  }
  a[p] = 1;
  for(int i = 0; i <= n; i++) {
    if(pre[i] != pre[i + 1]) a[i + 1] = pre[i + 1] + 1;
  }
  for(int i = n + 1; i; i--) {
    if(suf[i] != suf[i - 1]) a[i - 1] = suf[i - 1] + 1;
  }
  for(int i = 1; i <= n; i++) {
    if(a[i]) used[a[i]] = 1;
  }
  int s = 1, t = n, now = n;
  while(s <= t) {
    while(now && used[now]) now--;
    if(a[s]) s++;
    else if(a[t]) t--;
    else if(pre[s] >= suf[t]) {
      used[a[s] = now] = 1;
    } else {
      used[a[t] = now] = 1;
    }
  }
  for(int i = 1; i <= n; i++) a[i]--;
  return vector<int> (a + 1, a + n + 1);
}