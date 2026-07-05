#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e4 + 5;
int oc,ot,pre[N],nxt[N];
vector<int> ans;
void init(int c,int t){
  oc = c,ot = t;
}
map<pair<int,int> ,int> mp;
int que(int l,int r){
  l--,r--;
  if (mp.count({l,r})){
    return mp[{l,r}];
  }
  return mp[{l,r}] = query(l,r);
}
vector<int> perm(int n){
  ans.clear();
  ans.resize(n,-1);
  mp.clear();
  for (int i = 1;i <= n;i++){
    pre[i] = i - 1,nxt[i] = i + 1;
  }
  int cnt = n;
  if ((oc == 11) || (oc == 12)){
    for (int i = 1;i <= n;i++){
      pre[i] = que(1,i);
    }
    int pos0 = 0;
    for (int i = 1;i <= n;i++){
      if (pre[i]){
        pos0 = i;
        break;
      }
    }
    int l = pos0,r = pos0,v = 0;
    ans[pos0 - 1] = 0;
    for (;(l > 1) || (r < n);){
      int nv = pre[r];
      ++r;
      ans[r - 1] = nv;
      for (int i = v + 1;i < nv;i++){
        --l;
        ans[l - 1] = i;
      }
      v = nv;
    }
    return ans;
  }
  auto del = [&](int x,int y){
    ans[x - 1] = y,cnt--;
    pre[nxt[x]] = pre[x],nxt[pre[x]] = nxt[x];
  };
  auto efl = [&](int pos,int rt,int v){
    int l = 1,r = rt;
    if (que(r,pos) >= v){
      return r;
    }
    while (l <= r){
      int mid = (l + r) >> 1;
      ((que(mid,pos) >= v)?l = mid + 1:r = mid - 1);
    }
    return r;
  };
  auto efr = [&](int pos,int lt,int v){
    int l = lt,r = n;
    if (que(pos,l) >= v){
      return l;
    }
    while (l <= r){
      int mid = (l + r) >> 1;
      ((que(pos,mid) >= v))?r = mid - 1:l = mid + 1;
    }
    return l;
  };
  int l = efr(1,1,1),r = l,v = 1;
  del(l,0);
  while (cnt){
    if (que(l,n) <= v){
      int nl = efl(n,l - 1,v + 1),nv = que(nl,r);
      for (int i = v,pos = nl;i < nv;i++){
        del(pos,i),pos = nxt[pos];
      }
      v = nv,l = nl;
    }
    else{
      int nr = efr(1,r + 1,v + 1),nv = que(l,nr);  
      for (int i = v,pos = nr;i < nv;i++,pos = pre[pos]){
        del(pos,i);
      }
      v = nv,r = nr;
    }
  }
  return ans;
}