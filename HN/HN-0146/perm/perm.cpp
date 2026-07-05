#include "perm.h"
#include<bits/stdc++.h>

using namespace std;

const int kMaxN=3e4+100;

int p,a[kMaxN],b[kMaxN];
vector<int>ans,po[kMaxN];
bool v[kMaxN];

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
  ans=vector<int>(n,0);
  fill(a,a+n,0),fill(b,b+n,0),fill(po,po+n,vector<int>()),fill(v,v+n,0),p=0;
  for(int i=n-2;i>=0;i--){
    a[i+1]=query(0,i);
    if(i==n-2||a[i+1]<a[i+2]){
      v[a[i+1]]=1,ans[i+1]=a[i+1];
    }else{
      po[a[i+1]].push_back(i+1);
    }
    if(!a[i+1]){
      p=i+1;
      break;
    }
  }
  v[0]=1;
  for(int i=0;i<p;i++){
    b[i]=query(i+1,n-1);
    if(i<1||b[i]<b[i-1]){
      v[b[i]]=1,ans[i]=b[i];
    }else{
      po[b[i]].push_back(i);
    }
  }
  for(int i=n-1,j=n-1;i>=0;i--){
    for(int k:po[i]){
      for(;v[j];j--);
      v[j]=1,ans[k]=j;
    }
  }
  return ans;
}
