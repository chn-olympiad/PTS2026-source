#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int l, r, v, k, _;
vector<int> res;
set<int> p;

int& q(int l, int r) { return _=query(l, r); }
void init(int c, int t) { return ; }
vector<int> perm(int n) {
  res.clear(), res.resize(n, 0);
  for(int i=0; i<n; i++)
    if(v=q(i, i)) { l=r=i, res[i]=0; break; }
  while(l!=0||r!=n-1) {
    bool fl=(l==0||q(l, n-1)!=v);
    if(fl) {
      int L=1, R=n-1-r, M, a;
      while(L<=R) M=L+R>>1, q(l, r+M)!=v? R=(a=M)-1, k=_: L=M+1;
      for(int i=r+1; i<r+a; i++) p.emplace(i);
      for(int i=v+1; i<=k-1; i++) { int x=*p.begin(); res[x]=i, p.erase(x); }
      res[r+=a]=v, v=k;
    } else {
      int L=1, R=l, M, a;
      while(L<=R) M=L+R>>1, q(l-M, r)!=v? R=(a=M)-1, k=_: L=M+1;
      for(int i=l-1; i>l-a; i--) p.emplace(i);
      for(int i=v+1; i<=k-1; i++) { int x=*p.rbegin(); res[x]=i, p.erase(x); }
      res[l-=a]=v, v=k;
    }
  }
  return res;
}
