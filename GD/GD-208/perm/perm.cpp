#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
using namespace std;

const int N = 2e5 + 10, M = 2e5 + 10;
const ll mod = 998244353;

void chkmax(ll& x, ll y){if(x < y) x = y;}
void chkmin(ll& x, ll y){if(x > y) x = y;}
void chkmax(int& x, int y){if(x < y) x = y;}
void chkmin(int& x, int y){if(x > y) x = y;}
void ADD(ll& x, ll y){x += y; (x >= mod) ? (x -= mod) : 0ll;}
void chkmod(ll& x){x = (x + mod) % mod;}

int query(int l, int r);

int mquery(int l, int r){
  if(l > r) return 0;
  return query(l, r);
}

void init(int c, int t){;}

int a[N], pre[N], suf[N], vis[N];

std::vector<int> perm(int n){
  int T = 0; vector<int> Lpos, Rpos;
  for(int i = 0; i < n; i++) a[i] = -1, vis[i] = 0;
  for(int i = 0; i < n; i++){
    pre[i] = mquery(i + 1, n - 1);
    if(i == 0 || pre[i] != pre[i - 1]) a[i] = pre[i], vis[a[i]] = 1, Lpos.pb(i);
    if(pre[i] == 0){T = i; break;}
  } //cerr << T << "\n"; 
  for(int i = n - 1; i > T; i--){
    suf[i] = mquery(0, i - 1);
    if(i == n - 1 || suf[i] != suf[i + 1]) a[i] = suf[i], vis[a[i]] = 1, Rpos.pb(i);
  } vector<int> ans; Rpos.pb(T);
  int pi = 0, l = Lpos.size() - 1, r = Rpos.size() - 1;
  while(l && r){
    if(a[Lpos[l - 1]] < a[Rpos[r - 1]]){
      for(int i = Lpos[l - 1] + 1; i < Lpos[l]; i++){
        while(vis[pi]) pi++;
        a[i] = pi; pi++;
      } l--;
    } else{
      for(int i = Rpos[r] + 1; i < Rpos[r - 1]; i++){
        while(vis[pi]) pi++;
        a[i] = pi; pi++;
      } r--;
    }
  }
  while(l){
    for(int i = Lpos[l - 1] + 1; i < Lpos[l]; i++){
      while(vis[pi]) pi++;
      a[i] = pi; pi++;
    } l--;
  }
  while(r){
    for(int i = Rpos[r] + 1; i < Rpos[r - 1]; i++){
      while(vis[pi]) pi++;
      a[i] = pi; pi++;
    } r--;
  }
  //assert(pi < n);
  for(int i = 0; i < n; i++) ans.pb(a[i]);
  return ans;
} 
