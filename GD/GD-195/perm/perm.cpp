#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N=3e4+5;
int C,T,L[N],R[N];
void init(int c,int t){
  C=c,T=t;
  return;
}
vector<int> solve1(int n){
  int l=0,r=0;
  // for(int i=0;i<n;i++) if(query(i,i)==1){L[0]=R[0]=l=r=i;break;}
  int x=0;
  int lim=__lg(n)+1;
  for(int k=lim;k>=0;k--) if(x+(1<<k)<n&&query(0,x+(1<<k)-1)==0) x+=(1<<k);
  L[0]=R[0]=l=r=x;
  for(int now=1;now<n;){
    bool flag=1;
    //倍增跳 或者二分找
    int ll=r+1,rr=n-1,ret=-1;
    if(query(l,rr)>now){
      while(ll<=rr){
        int mid=ll+rr>>1;
        if(query(l,mid)>now) rr=mid-1,ret=mid;
        else ll=mid+1; 
      }
      if(ret!=-1){
        int q=query(l,ret)-1;
        r=ret;flag=0;
        for(int k=now+1;k<=q;k++) L[k]=l,R[k]=r;
        L[now]=R[now]=ret;
        now=q+1;
      }
    }
    if(!flag) continue;
    ll=0,rr=l-1,ret=-1;
    while(ll<=rr){
      int mid=ll+rr>>1;
      if(query(mid,r)>now) ll=mid+1,ret=mid;
      else rr=mid-1; 
    }
    if(ret!=-1){
      int q=query(ret,r)-1;
      l=ret;flag=0;
      for(int k=now+1;k<=q;k++) L[k]=l,R[k]=r;
      L[now]=R[now]=ret;
      now=q+1;
    }
  }
  vector<int> ans(n,-1);
  for(int i=0;i<n;i++) if(L[i]==R[i]) ans[L[i]]=i;
  for(int i=0;i<n;i++)
    for(int j=L[i];j<=R[i];j++)
      if(ans[j]==-1){ans[j]=i;break;}
  return ans;
}
vector<int> solve2(int n){
  int l=0,r=0;
  L[0]=R[0]=0;
  int now=1;
  for(int i=1;i<n;i++){
    int q=query(0,i)-1;
    if(q>=now){
      L[now]=R[now]=i;
      for(int j=now+1;j<=q;j++) L[j]=0,R[j]=i;
      now=q+1;
    }
  }
  vector<int> ans(n,-1);
  for(int i=0;i<n;i++) if(L[i]==R[i]) ans[L[i]]=i;
  for(int i=0;i<n;i++)
    for(int j=L[i];j<=R[i];j++)
      if(ans[j]==-1){ans[j]=i;break;}
  return ans;
}
vector<int> perm(int n){
  for(int i=1;i<=n;i++) L[i]=R[i]=0;
  if(C==9||C==10){
    return solve2(n);
  }
  return solve1(n);
}