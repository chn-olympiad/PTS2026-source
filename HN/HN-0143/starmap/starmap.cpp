#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

void init(int c, int t){
  return;
}
void invert(vector<int> s);
void report(int c);
int a[505][505];
vector<vector<int> > ans;
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
  ans.clear();
  for(int i = 1; i <= n; i++){
    for(int j = 1; j <= n; j++){
      a[i][j] = 0;
    }
  }
  for(int i = 0; i < m; i++){
    a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
  }
  for(int i = 2; i <= n; i++){
    for(int j = i + 1; j <= n; j++){
      if(a[i][j] == 0){
        a[i][j] = 1, a[j][i] = 1;
        a[1][i] ^= 1, a[1][j] ^= 1;
        a[i][1] ^= 1, a[j][1] ^= 1;
        ans.push_back({1, i, j});
      }
    }
  }
  for(int i = 2; i <= n; i++){
    for(int j = i + 1; j <= n; j++){
      if(a[1][i] == 0 && a[1][j] == 0){
        ans.push_back({1, i, j});
        a[1][i] = a[1][j] = 1;
        a[i][1] = a[j][1] = 1;
        a[i][j] ^= 1, a[j][i] ^= 1;
        break;
      }
    }
  }
  int cnt = 0;
  for(int i = 1; i <= n; i++){
    for(int j = i + 1; j <= n; j++){
      cnt += a[i][j];
    }
  }
  report(cnt);
  for(int i = 0; i < ans.size(); i++){
    invert(ans[i]);
  }
  return;
}