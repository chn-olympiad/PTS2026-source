#include<bits/stdc++.h>
#include "perm.h"

//duo ce qing kong!!!

using namespace std;

int type, n;

void init(int c, int t){ type = c; }

namespace sub1{

int res[11][11], tmp[11], a[11];
bool vis[11], flag;

bool Check(int r){
  int mex = 0, s = 0;
  for(int l = r; l >= 0; l--){
  	s |= 1 << a[l];
  	for(; s >> mex & 1; mex++);
  	if(mex != res[l][r]) return 0;
  }
  return 1;
}

void DFS(int u){
  if(flag) return;
  if(u == n){
  	flag = 1;
  	for(int i = 0; i < n; i++) tmp[i] = a[i];
  	return;
  }
  for(int i = 0; i < n; i++){
  	if(!vis[i]){
  	  a[u] = i;
  	  if(Check(u)){
  	  	vis[i] = 1;
  	  	DFS(u + 1);
  	  	vis[i] = 0;
  	  }
  	}
  }
}

vector<int> Solve(){
  for(int i = 0; i < n; i++){
  	for(int j = i; j < n; j++) res[i][j] = query(i, j);
  }
  flag = 0;
  DFS(0);
  vector<int> ans(n);
  for(int i = 0; i < n; i++) ans[i] = tmp[i];
  return ans;
}

}

namespace sub2{

bool vis[30001];

vector<int> Solve(){
  vector<int> ans(n);
  for(int i = 0; i < n; i++) vis[i] = 0, ans[i] = -1;
  vis[0] = 1, ans[0] = 0;
  for(int i = 1, last = 1; i < n; i++){
  	int now = query(0, i);
  	if(now != last) ans[i] = last, vis[last] = 1;
  	last = now;
  }
  for(int i = 0, v = 0; i < n; i++){
  	if(ans[i] == -1){
  	  for(; vis[v]; v++);
  	  ans[i] = v, v++;
  	}
  }
  return ans;
}

}

vector<int> perm(int n_){
  n = n_;
  if(type <= 3){
  	return sub1::Solve();
  }else if(type >= 9 && type <= 10){
  	return sub2::Solve();
  }else{
  	return vector<int>{114514, 1919810};
  }
}