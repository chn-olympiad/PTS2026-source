


#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<vector>
#include<ctime>

#include "perm.h"

using namespace std;

template<typename T>inline void read(T &x){
  x=0;int f=0;char c=getchar();
  while(c<'0'||c>'9'){if(c=='-')f=1;c=getchar();}
  while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
  if(f)x=~x+1;
}

const int N=3e4+5;

struct node{
  int l,r,val;
} a[N];
int cnt,b[N],used[N],usedp[N];
vector<int> res;

vector<int> perm(int n){
  
  cnt=0;res.clear();
  
  if(n==1){
    res.push_back(0);
    return res;
  }
  
  a[++cnt]=(node){0,n-1,n};
  
  int L=0,R=n-1,vall=query(1,n-1),valr=query(0,n-2);
  while(L<R){
    int lstl=vall,lstr=valr;
    while(lstl==vall&&lstr==valr){
      if(vall>valr){
        L++;
        if(L!=R)vall=query(L+1,n-1);
        else vall=0;
      }else {
        R--;
        if(L!=R)valr=query(0,R-1);
        else valr=0;
      }
    }
    a[++cnt]=(node){L,R,max(lstl,lstr)};
  }
  
  int nowl=a[cnt].l,nowr=a[cnt].r;
  for(int i=0;i<n;++i)used[i]=0,usedp[i]=0;
  usedp[nowl]=1,used[0]=1,b[nowl]=0;
  for(int i=cnt-1;i>=1;--i){
    int val=a[i+1].val;
    int pos=((a[i].l!=a[i+1].l)?a[i].l:a[i].r);
    usedp[pos]=1,used[val]=1,b[pos]=val;
  }
  int j=0;
  for(int i=cnt;i>=1;--i){
    while(nowl>a[i].l){
      nowl--;
      if(usedp[nowl])continue;
      while(used[j])j++;
      used[j]=1,b[nowl]=j;
    }
    while(nowr<a[i].r){
      nowr++;
      if(usedp[nowr])continue;
      while(used[j])j++;
      used[j]=1,b[nowr]=j;
    }
  }
  
  for(int i=0;i<n;++i)res.push_back(b[i]);
  
  return res;
}

void init(int c,int t){
  
  return;
}

