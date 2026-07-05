#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

const int MAX = 3e4 + 5;

int a[MAX];

int C, T, ul, ur, ux, u;
vector<int> ans;
queue<int> d;

void init(int c, int t){
  C = c, T = t;
  return;
}

void wk1(int n){
  int l = ur + 1, r = n - 1, mid;
  while(l < r){
    mid = (l + r) >> 1;
    u = query(ul, mid);
    if(u > ux){r = mid;}
    else{l = mid + 1;}
  }
  u = query(ul, l);
  a[l] = ux;
  for(int i = ur + 1; i < l; i++) d.push(i);
  for(int i = ux + 1; i < u; i++){a[d.front()] = i;d.pop();}
  ux = u, ur = l;
}

void wk2(int n){
  int l = 0, r = ul - 1, mid;
  while(l < r){
    mid = (l + r + 1) >> 1;
    u = query(mid, ur);
    if(u > ux){l = mid;}
    else{r = mid - 1;}
  }
  u = query(l, ur);
  a[l] = ux;
  for(int i = l + 1; i < ul; i++) d.push(i);
  for(int i = ux + 1; i < u; i++){a[d.front()] = i; d.pop();};
  ux = u, ul = l;
}

std::vector<int> perm(int n){
  ans.resize(n);
  ul = ur = u = ux = 0;
  for(int i = 0; i < n; i++){
    a[i] = 0, ans[i] = i;
  }
  if(9 <= c && c <= 10){
    a[0] = 0;
    ux = 1;
    for(int i = 1; i < n; i++){
      u = query(0, i);
      if(u > ux){
        a[i] = ux;
        for(int j = ux + 1; j < u; j++){
          a[d.front()] = j;
          d.pop();
        }
        ux = u;
      }else{
        d.push(i);
      }
    }
    for(int i = 0; i < n; i++) ans[i] = a[i];
    return ans;
  }
  int l = 0, r = n, mid;
  while(l < r){
    mid = (l + r) >> 1;
    if(query(1, mid)){
      r = mid;
    }else{
      l = mid + 1;
    }
  }
  ul = ur = l;
  ux = 1;
  while(ux < n){
    bool lr = (query(ul, n - 1) > ux);
    if(lr) wk1(n);
    else wk2(n);
  }
  for(int i = 0; i < n; i++) ans[i] = a[i];
  return ans; 
}