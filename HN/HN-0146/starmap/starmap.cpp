#include "starmap.h"
#include<bits/stdc++.h>

using namespace std;

vector<vector<int>>o;
bool e[600][600];

void init(int c, int t) {
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
  for(int i=1;i<=n;i++){
    for(int j=1;j<=n;j++){
      e[i][j]=0;
    }
  }
  for(int i=0;i<m;i++){
    e[u[i]][v[i]]=e[v[i]][u[i]]=1;
  }
  o.clear();
  if(k==2){
for(int i=1;i<=n;i++){
  for(int j=i+1;j<=n;j++){
    if(!e[i][j]){
      o.push_back({i,j}),e[i][j]=1;
    }
  }
}
  }else{
  for(int i=n,la=0;i>=1;i--){
    la=0;
    for(int j=1;j<i;j++){
      if(!e[j][i]){
        if(la){
          o.push_back({la,j,i}),e[j][i]=1,e[la][i]^=1,e[la][j]^=1;
        }else{
          la=j;
        }
      }
    }
  }
  for(int i=1;i<=n;i++){
    for(int j=i+1,la=0;j<=n;j++){
      if(!e[i][j]){
        for(int k=j+1;k<=n;k++){
          if(!e[j][k]){
            o.push_back({i,j,k}),e[i][j]=e[j][k]=1,e[i][k]^=1;
            break;
          }
        }
        if(!e[i][j]){
          if(la){
            o.push_back({i,la,j}),e[i][j]=e[i][la]=1,e[la][j]^=1,la=0;
          }else{
            la=j;
          }
        }
      }
    }
  }
  }
  int cnt=0;
  for(int i=1;i<=n;i++){
    for(int j=1;j<i;j++){
      cnt+=e[j][i];
    }
  }
  report(cnt);
  for(auto i:o){
    invert(i);
  }
}