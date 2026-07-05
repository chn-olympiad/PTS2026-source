#include <bits/stdc++.h>
#include "perm.h"

// using namespace std;

const int MAXN = 3e4 + 10;

int pre[MAXN], suf[MAXN], p[MAXN];
bool v[MAXN];
std::vector<int> ans;

struct E1{
  int r, x;
  bool operator< (const E1 &i) const{
    return r < i.r;
  }
};
std::vector<E1> pid[MAXN];
std::multiset<E1> s;

struct E{
  int id, mn, mx;
  bool operator< (const E &i) const{
    if(mn != i.mn) return mn < i.mn;
    return mx < i.mx;
  }
} a[MAXN];

void init(int c, int t) {
  return;
}
std::vector<int> perm(int n) {
  ans.clear(), s.clear();
  for(int i = 0; i < n; i++){
    p[i] = -1, v[i] = a[i].mn = 0, a[i].mx = n - 1, a[i].id = i;
    pre[i] = suf[i] = 0, pid[i].clear();
  } 

  pre[n - 1] = n, suf[0] = n;
  int p0 = 0;
  for(int i = n - 2; i >= 0; i--){
    pre[i] = query(0, i);
    if(pre[i] == 0){
      p0 = i + 1;
      break;
    } 
  } 
  for(int i = 1; i < n; i++){
    suf[i] = query(i, n - 1);
    if(i == p0) break;
  }

  for(int i = 0, j = 0; i < n - 1; i++){
    a[pre[i]].mn = std::max(a[pre[i]].mn, i + 1);
    while(j < n && j < pre[i]) a[j].mx = std::min(a[j].mx, i), j++;
  }
  for(int i = n - 1, j = 0; i >= 1; i--){
    a[suf[i]].mx = std::min(a[suf[i]].mx, i - 1);
    while(j < n && j < suf[i]) a[j].mn = std::max(a[j].mn, i), j++;
  }

  std::sort(a, a + n);
  for(int i = 0; i < n; i++){
    if(a[i].mn == a[i].mx) p[a[i].mn] = a[i].id, v[a[i].id] = 1;
    else pid[a[i].mn].push_back({a[i].mx, a[i].id});
  }
  for(int i = 0; i < n; i++){
    sort(pid[i].begin(), pid[i].end());
  }

  for(int i = 0, j = 0; i < n; i++){
    for(E1 x: pid[i]) s.insert(x);
    if(p[i] == -1){
      E1 x = *s.begin();
      s.erase(s.find(x));
      p[i] = x.x, v[x.x] = 1;
    }
    ans.push_back(p[i]);
  }
  // std::cout << "Done" << '\n';
  return ans;
}
