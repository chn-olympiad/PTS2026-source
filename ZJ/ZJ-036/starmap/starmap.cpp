#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int deg[N];
void init(int c, int t) {
  return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
  for(int i=1;i<=n;i++)deg[i]=(n-1)&1;
  for(int i=0;i<m;i++)deg[u[i]]^=1,deg[v[i]]^=1;
  int cnt=0;
  for(int i=1;i<=n;i++)cnt+=deg[i];
  if(k&1){
    report(n*(n-1)/2-cnt/2);
  }else report(n*(n-1)/2);
  for(int i=0;i<=n;i++)deg[i]=0;
}