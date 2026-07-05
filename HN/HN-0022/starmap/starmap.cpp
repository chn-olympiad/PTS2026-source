#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int kN = 510;
int cid;
void init(int c, int t){
  cid = c;
  return;
}
namespace Sub3{
  int a[kN][kN];
  struct node{
    int x;
    vector<int> y;
    bool friend operator < (node a, node b){
      return a.x < b.x;
    }
  };
  priority_queue<node> que;
  vector< vector<int> > ans;
  void main(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) a[i][j] = 0;
    ans.clear();
    while(!que.empty()) que.pop();
    int cnt = m;
    for(int i = 0; i < m; i++){
      a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
    }
    for(int i = 1; i <= n; i++){
      for(int j = i + 1; j <= n; j++){
        for(int l = j + 1; l <= n; l++){
          int _ = a[i][j] + a[i][l] + a[j][l];
          if(_ <= 1){
            que.push({3 - 2 * _, std::vector<int>{i, j, l}});
          }
        }
      }
    }
    while(p && !que.empty()){
      node u = que.top(); que.pop();
      cnt += u.x; ans.push_back(u.y);
      p--;
    }
    report(cnt);
    for(auto it : ans) invert(it);
  }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
  if(cid >= 5 && cid <= 7){
    Sub3::main(n, m, k, p, u, v); return ;
  }
  // report(6);
  // invert(std::vector<int>{1, 3});
  // invert(std::vector<int>{1, 4});
  // invert(std::vector<int>{2, 4});
  // invert(std::vector<int>{3, 4});
}
