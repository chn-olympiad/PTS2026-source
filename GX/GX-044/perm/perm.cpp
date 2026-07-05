#include "perm.h"
#include<bits/stdc++.h>
const int N = 3e4 + 10;

int b[N];
std::map<std::pair<int, int>, int>mp;

void init(int c, int t) {
  return;
}

int QUERY(int l, int r){
  if(!mp.count({l, r})) 
    mp[{l, r}] = query(l, r);
  return mp[{l, r}];
}

std::vector<int> perm(int n) {
  
  std::vector<int>tmp, pos;
  std::map<std::pair<int, int>, int>().swap(mp);
  for(int i = 0; i < n; i ++) b[i] = 0;
  int cnt = 0;
  int L = -1, R = -1, flag = -1;
  //find0
  int l = 0, r = n;
  int mid = (l + r) >> 1;
  while(l < r){
    mid = (l + r) >> 1;
    flag = QUERY(l, mid);
    if(flag == cnt) l = mid + 1;
    else r = mid;
  }
  if(l == r){
    tmp.push_back(l);
    pos.push_back(l);
    b[l] = 1;
    L = R = l;
    cnt ++;
    flag = QUERY(L, R);
  }

  //find num
  while(cnt < n){
    flag = QUERY(0, R);
    if(flag == cnt){
      l = R + 1, r = n - 1;
      while(l < r){
        mid = (l + r) >> 1;
        flag = QUERY(L, mid);
        if(flag == cnt) l = mid + 1;
        else r = mid;
      }
      if(l == r){
        tmp.push_back(l);
        pos.push_back(l);
        b[l] = 1;
        L = L, R = l;
        cnt ++;

        flag = QUERY(L, R);
        if(flag > cnt){
          for(int i = L + 1; i <= R - 1; i ++){
            if(cnt == flag) break;
            if(!b[i]){
              tmp.push_back(i);
              pos.push_back(i);
              b[i] = 1;
              cnt ++;
            }
          }
        }

      }
    }
    else{
      l = 0, r = L - 1;
      while(l < r){
        mid = (l + r + 1) >> 1;
        flag = QUERY(mid, R);
        if(flag == cnt) r = mid - 1;
        else l = mid;
      }
      if(l == r){
        tmp.push_back(l);
        pos.push_back(l);
        b[l] = 1;
        L = l, R = R;
        cnt ++;

        flag = QUERY(L, R);
        if(flag > cnt){
          for(int i = L + 1; i <= R - 1; i ++){
            if(cnt == flag) break;
            if(!b[i]){
              tmp.push_back(i);
              pos.push_back(i);
              b[i] = 1;
              cnt ++;
            }
          }
        }

      }
    }

    if(L == 0 && R == n - 1){
      for(int i = 0; i < n; i ++){
        if(!b[i]){
          tmp.push_back(i);
          pos.push_back(l);
        }
      }
      break;
    }
  }
  for(int i = 0; i < n; i ++){
    pos[tmp[i]] = i;
  }

  return pos;
}
