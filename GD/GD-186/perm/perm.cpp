#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int,int){}
vector<int>perm(int n){
  int p0=0;
  vector<int>l(n),r(n),p(n),pos(n,-1);
  r[0]=l[n-1]=n;
  for(int i=n-2;i>=0&&!p0;i--){
    l[i]=query(0,i);
    if(!l[i])p0=i+1;
  }
  for(int i=p0;i>0;i--)r[i]=query(i,n-1);
  for(int i=p0+1;i<n;i++)if(l[i]!=l[i-1])p[i]=l[i-1],pos[l[i-1]]=i;
  for(int i=p0-1;i>=0;i--)if(r[i]!=r[i+1])p[i]=r[i+1],pos[r[i+1]]=i;
  for(int i=0,j=p0-1,k=p0+1,l=p0,r=p0;i<n;i++){
    if(pos[i]!=-1){
      l=min(l,pos[i]),r=max(r,pos[i]);
      continue;
    }
    while(j>l){
      if(!p[j]){
        p[j]=i;
        goto tag;
      }
      j--;
    }
    while(k<r){
      if(!p[k]){
        p[k]=i;
        goto tag;
      }
      k++;
    }
    tag:;
  }
  return p;
}
