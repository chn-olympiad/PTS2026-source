#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int kM = 1e5 + 5;
int n, cnt, a[kM], b[kM], p[kM], c[kM], id[kM];
void init(int c, int t){
  return;
}
int query(int l, int r);
vector<int> ans;
bool cmp(int a, int b){
  return c[a] > c[b];
}
vector<int> perm(int n){
  ans.clear();
  fill(a + 1, a + 1 + n, -1);
  int last = 1e9;
  for(int i = 1; i < n; i++){
    int tmp = query(i, n - 1);
    if(tmp < last) a[i] = tmp;
    last = tmp;
    if(tmp == 0) break;
  }
  last = 1e9;
  for(int i = n; i >= 1; i--){
    if(a[i] != -1) break;
    int tmp = query(0, i - 2);
    if(tmp < last) a[i] = tmp;
    last = tmp;
    if(tmp == 0) break;
  }
  fill(p + 0, p + n, 1);
  for(int i = 1; i <= n; i++){
    if(a[i] != -1) p[a[i]] = 0;
    id[i] = i;
  }
  cnt = 0;
  for(int i = n - 1; ~i; i--){
    if(p[i]) b[++cnt] = i;
  }
  fill(p + 0, p + n + 1, 0);
  fill(c + 0, c + n + 1, 0);
  for(int i = 1; i <= n; i++){
    int t = a[i - 1];
    for(; (a[i] == -1); i++) c[i] = t;
  }
  for(int i = n; i; i--){
    int t = a[i + 1];
    for(; (a[i] == -1); i--) c[i] = max(c[i], t);
  }
  sort(id + 1, id + 1 + n, cmp);
  for(int i = 1; i <= cnt; i++){
    a[id[i]] = b[i];
  }
  for(int i = 1; i <= n; i++){
    ans.push_back(a[i]);
  }
  return ans;
}
