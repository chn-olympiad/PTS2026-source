#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
  int p=-1,lst=n;
  vector<int> ret(n,-1);
  for(int i=n-2; i>=0; i--){
    int u=query(0,i);
    if(u==0){
      p=i+1;
      ret[i+1]=0;
      break;
    }
    else{
      if(u!=lst){
        ret[i+1]=u;
      }
      lst=u;
    }
    if(i==0){
      p=0;
      ret[0]=0;
    }
  }
  //cerr<<"p="<<p<<endl;
  if(p>0){
    lst=n;
    for(int i=1; i<=p; i++){
      int u=query(i,n-1);
      if(u!=lst){
        ret[i-1]=u;
      }
      lst=u;
    }
  }
  vector<int> bc(n);
  for(auto p:ret){
    //cerr<<p<<' ';
    if(p!=-1) bc[p]=1;
  }
  //cerr<<endl;
  vector<int> t;
  for(int i=n-1; i>=0; i--){
    if(bc[i]==0) t.emplace_back(i);
  }
  int l=p,r=p;
  while(l!=0||r!=n-1){
    int x=l-1,y=r+1;
    while(x>=0&&ret[x]==-1) x--;
    while(y<n&&ret[y]==-1) y++;
    if(l==0||(r!=n-1&&ret[x]>ret[y])){
      r++;
      while(r!=y){
        ret[r]=t.back();
        t.pop_back();
        r++;
      }
    }
    else{
      l--;
      while(l!=x){
        ret[l]=t.back();
        t.pop_back();
        l--;
      }
    }
  }
  return ret;
}

/*

g++ grader.cpp perm.cpp -o i -std=gnu++14 -O2 -static

*/

