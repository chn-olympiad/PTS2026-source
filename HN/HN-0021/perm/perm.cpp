#include<bits/stdc++.h>
#include "perm.h"
const int N=3e4+5;
int id[N],v[N],ans[N],vis[N],p[N];
void init(int c, int t){ 
  return;
}
std::vector<int> perm(int n){ 
  int l=0,r=n-1,cnt=0;
  for(int i=0;i<n;i++) vis[i]=0;
  while(l<r){
    int mid=l+r>>1; 
    if(query(0,mid)==0) l=mid+1;
    else r=mid;
  }
  id[++cnt]=l,v[cnt]=0,vis[0]=1;
  int L=l,R=l,nxt=1; 
  while(L!=0 || R!=n-1){ 
    int tp=(R==n-1?n:query(0,R));
    if(tp!=nxt){//nxt:[0,L-1]
      int it=L-1,tp=0;
      while(1){
        tp=query(it,R);
        if(tp!=nxt) break;
        --it;
      }
      id[++cnt]=it,v[cnt]=nxt,vis[nxt]=1,p[cnt]=L,L=it,nxt=tp;
    }
    else{//nxt:[R+1,n-1]
      int it=R+1,tp=0;
      while(1){
        tp=query(L,it);
        if(tp!=nxt) break;
        ++it;
      }
      id[++cnt]=it,v[cnt]=nxt,vis[nxt]=1,p[cnt]=R,R=it,nxt=tp;
    }
  }
  int no_do=0;
  for(int i=1;i<=cnt;i++){
    ans[id[i]]=v[i];
    if(i!=1){
      if(p[i]<id[i]){
        for(int j=p[i]+1;j<id[i];j++){
          while(vis[no_do]) ++no_do;
          ans[j]=no_do,++no_do;
        }
      }
      else{
        for(int j=id[i]+1;j<p[i];j++){
          while(vis[no_do]) ++no_do;
          ans[j]=no_do,++no_do;
        }
      }
    } 
  }
  std::vector<int>as;
  for(int i=0;i<n;i++) as.push_back(ans[i]);
  return as;
}
