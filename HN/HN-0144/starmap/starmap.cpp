#include "starmap.h"
#include<bits/stdc++.h> 
using namespace std;
int id[20][20],qe[1 << 28],l,r,e[100],se[100][20],be[20],res = 0;
int oc,ot;
short dp[1 << 28];
char lst[1 << 28];
void dfs(int x,int n,int nk,int k){
  if (x > n){
    if (k == nk){
      e[++res] = 0;
      for (int i = 1;i <= k;i++){
        se[res][i] = be[i];
        for (int j = i + 1;j <= k;j++){
          e[res] |= 1 << id[be[i]][be[j]];
        }
      }
    }
    return;
  }
  dfs(x + 1,n,nk,k);
  be[k + 1] = x;
  dfs(x + 1,n,nk,k + 1);
}
void init(int c, int t){
  oc = c,ot = t;
  
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v){
  int cnt = 0;
  for (int i = 1;i <= n;i++){
    for (int j = i + 1;j <= n;j++){
      id[i][j] = cnt;
      cnt++;
    }
  }
  res = 0,dfs(1,n,k,0);
  int zt = 0;
  fill(dp,dp + (1 << cnt),1e9);
  for (int i = 0;i < m;i++){
    zt |= (1 << id[u[i]][v[i]]);
  }
  l = 1,r = 0;
  dp[zt] = 0,qe[++r] = zt;
  pair<int,int> ans = {0,0};
  while (r >= l){
    int x = qe[l++];
    if (dp[x] > p){
      break;
    }
    ans = max(ans,make_pair(__builtin_popcount(x),x));
    if (dp[x] == p){
      break;
    }
    for (int i = 1;i <= res;i++){
      if (dp[x ^ e[i]] > dp[x] + 1){
        dp[x ^ e[i]] = dp[x] + 1;
        qe[++r] = x ^ e[i];
        lst[x ^ e[i]] = i;
      }
    }
  }
  report(ans.first);
  int x = ans.second;
  while (x ^ zt){
    vector<int> s;
    for (int i = 1;i <= k;i++){
      s.push_back(se[lst[x]][i]);
    }
    invert(s);
    x ^= e[lst[x]];
  }
}
/*
every cute_zrr 
zrr problem 
lesser than 100,die 
total lesser than 250 
can't join sheng team
I am 250
good problem a,good problem
*/