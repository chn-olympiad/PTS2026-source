#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int kN = 30010;
int cid;
namespace SubA{
  vector<int> ans;
  int a[kN], ma[kN];
  std::vector<int> main(int n){
    for(int i = 0; i < n; i++) a[i] = n + 1, ma[i] = 0;
    a[0] = 0;
    ans.clear();
    int lstx = 1, lsti = 0;
    for(int i = 1; i < n; i++){
      int x = query(0, i);
      if(x > lstx){
        a[i] = lstx;
        int tmp = x;
        for(int j = i - 1; j > lsti; j--){
          tmp--;
          if(tmp > lstx) a[j] = tmp;
          else break;
        }
        lstx = x, lsti = i;
      }
    }
    for(int i = 0; i < n; i++) if(a[i] < n) ma[a[i]] = 1;
    int x = 0;
    for(int i = 0; i < n; i++){
      if(a[i] < n) ans.push_back(a[i]);
      else{
        while(ma[x]) ++x;
        ma[x] = 1;
        ans.push_back(x);
      }
    }
    return ans;
  }
}
namespace SubB{
  vector<int> ans;
  int a[kN], ma[kN];
  std::vector<int> main(int n){
    if(n == 1){return std::vector<int>{0};}
    for(int i = 0; i < n; i++) a[i] = 0, ma[i] = 0;
    ans.clear();
    int r = n - 1; int lstx = n;
    for(int i = 1; i <= r; i++){
      int x = query(i, n - 1);
      a[i - 1] = x;
      while(lstx > x + 1){
        lstx--;
        a[r] = lstx;
        r--;
      }
      lstx = x;
    }
    for(int i = 0; i < n; i++) ans.push_back(a[i]);
    return ans;
  }
}
namespace Sub1{
  int ma2[20], n, a[20], ma[20], p[20][20];
  bool fg;
  vector<int> ans;
  bool check(int l, int r){
    for(int i = 0; i <= n; i++) ma2[i] = 0;
    for(int i = l; i <= r; i++) ma2[a[i]] = 1;
    int x = 0;
    while(ma2[x]) ++x;
    return (x == p[l][r]);
  }
  void dfs(int x){
    if(fg) return ;
    if(x == n){
      bool f = 1;
      for(int i = 0; i < n; i++){
        for(int j = i; j < n; j++){
          if(!check(i, j)){
            f = 0; break;
          }
        }
        if(!f) break;
      }
      if(f){
        fg = 1; 
        for(int i = 0; i < n; i++) ans.push_back(a[i]);
      }
      return ;
    }
    for(int i = 0; i < n; i++){
      if(!ma[i]){
        ma[i] = 1; a[x] = i; 
        dfs(x + 1);
        ma[i] = 0;
      }
    }
  }
  std::vector<int> main(int N){
    n = N;
    for(int i = 0; i < n; i++){
      for(int j = i; j < n; j++){
        p[i][j] = query(i, j);
      }
    }
    ans.clear();
    fg = 0;
    for(int i = 0; i < n; i++) ma[i] = 0;
    dfs(0);
    if(ans.size() == 0){
      ans.push_back(-1);
      for(int i = 0; i < n; i++){
        for(int j = i; j < n; j++){
          ans.push_back(p[i][j]);
        }
      }
    }
    return ans;
  }
}
void init(int c, int t) {
  cid = c;
  return;
}
std::vector<int> perm(int n) {
  if(cid >= 9 && cid <= 10) return SubA::main(n);
  if(cid >= 11 && cid <= 12)  return SubB::main(n);
  if(cid <= 3) return Sub1::main(n);
  reutrn SubB::main(n);
}
