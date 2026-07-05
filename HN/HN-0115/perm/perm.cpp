#include "perm.h"
#include<bits/stdc++.h>

using namespace std;

int nw = 0, nw2 = 0;

void init(int c, int t) {
  if(c == 9 || c == 10){
    nw = 1;
  }
  if(c == 11 || c == 12){
    nw2 = 1;
  }
  return ;
}

std::vector<int> perm(int n){
  int now = 0;
  if(!nw){
    int lx = 0, rx = n;
    while(lx < rx){
      int mid = (lx + rx) >> 1;
      int now = query(0, mid - 1);
      now > 0 ? rx = mid : lx = mid + 1;
    }
    now = lx;
  }
  set<int> s;
  vector<int> ans;
  ans.resize(n + 5);
  for(int i = 1, l = now, r = now, nowmex = 1; i < n; i++){
    if(nw2){
      if(l > 1){
        int x = query(l - 1, r);
        if(x <= i){
          r++;
          ans[r] = i;
        }
        else{
          l--;
          ans[l] = i;
        }
      }
      else{
        r++;
        ans[r] = i;
      }
      continue;
    }
    int x = -1;
    if(l == 1 || r == n){
      if(l == 1){
        while(x <= i){
          r++;
          s.insert(r);
          x = query(l, r);
        }
        ans[r] = i;
        for(int j = i + 1; j < x; j++){
          ans[*s.begin()] = j;
          s.erase(s.begin());
        }
        i = x;
      }
      else{
        x = -1;
        while(x <= i){
          l--;
          s.insert(l - 1);
          x = query(l, r);
        }
        ans[l] = i;
        for(int j = i + 1; j < x; j++){
          ans[*s.begin()] = j;
          s.erase(s.begin());
        }
      }
      continue;
    }
    x = query(1, r);
    if(x <= i){
      while(x <= i){
        r++;
        s.insert(r);
        x = query(l, r);
      }
      ans[r] = i;
      for(int j = i + 1; j < x; j++){
        ans[*s.begin()] = j;
        s.erase(s.begin());
      }
      i = x;
    }
    else{
      x = -1;
      while(x <= i){
        l--;
        s.insert(l - 1);
        x = query(l, r);
      }
      ans[l] = i;
      for(int j = i + 1; j < x; j++){
        ans[*s.begin()] = j;
        s.erase(s.begin());
      }
    }
  }
  vector<int> ttttt;
  for(int i = 0; i < n; i++){
    ttttt.push_back(ans[i]);
  }
  return ttttt;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
