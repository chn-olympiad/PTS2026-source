#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N1=3e4+5,N2=15,N3=105;
int cas;
void init(int c, int t){
  cas=c;
  return;
}
vector <int> ans;
bool conf[N1];
int p0;
void getp0(int n){
  int l=0,r=n-1;
  while(l<r){
    int mid=(l+r)>>1;
    if(query(l,mid)) r=mid;
    else l=mid+1;
  }
  p0=l;
  ans[p0]=0;
  conf[0]=true;
}
void bailan(int n){
  queue <int> qu;
  for(int i=0;i<n;i++) if(!conf[i]) qu.push(i);
  for(int i=0;i<n;i++){
    if(ans[i]!=-1) continue;
    ans[i]=qu.front();
    qu.pop();
  }
}
//1~3
int qy1[N2][N2];
void solve1(int n){
  for(int l=0;l<n;l++)
    for(int r=l;r<n;r++)
      qy1[l][r]=query(l,r);
  for(int i=0;i<n;i++){
    for(int j=i-1;j>=0;j--){
      if(qy1[j][i]<=qy1[j][i-1]) continue;
      ans[i]=qy1[j][i-1];
      conf[ans[i]]=true;
    }
    for(int j=i+1;j<n;j++){
      if(qy1[i][j]<=qy1[i+1][j]) continue;
      ans[i]=qy1[i+1][j];
      conf[ans[i]]=true;
    }
  }
  for(int i=0;i<n;i++)
    for(int j=0;j<n;j++)
     qy1[i][j]=0;
  bailan(n);
}
//4~8
int qy2[N2][N2];
bool inv[N2][N2];
void solve2(int n){
  getp0(n);
  for(int i=0;i<=p0;i++)
    for(int j=p0;j<n;j++){
      qy2[i][j]=query(i,j);
      for(int k=i;k<=j;k++) inv[qy2[i][j]][k]=true;
    }
  for(int i=0;i<p0;i++)
    for(int j=p0;j<n;j++){
      if(qy2[i][j]<=qy2[i+1][j]) continue;
      ans[i]=qy2[i+1][j];
      conf[ans[i]]=true;
    }
  for(int i=p0+1;i<n;i++)
    for(int j=0;j<p0;j++){
      if(qy2[j][i]>=qy2[j][i-1]) continue;
      ans[i]=qy2[j][i-1];
      conf[ans[i]]=true;
    }
  for(int i=0;i<n;i++)
    for(int j=0;j<n;j++)
      qy2[i][j]=0;
  bailan(n);
}
//9,10
int qy3[N1];
void solve3(int n){
  for(int i=1;i<n;i++) qy3[i]=query(0,i);
  for(int i=1;i<n;i++){
    if(qy3[i]<=qy3[i-1]) continue;
    ans[i]=qy3[i-1];
    conf[ans[i]]=true;
  }
  bailan(n);
  for(int i=0;i<n;i++) qy3[i]=0;
}
//11,12
int qy4[N1];
void solve4(int n){
  getp0(n);
  for(int i=p0+1;i<n;i++) qy4[i]=query(0,i);
  for(int i=0;i<p0;i++) qy4[i]=query(i,n-1);
  qy4[p0]=query(p0,n-1);
  for(int i=0;i<p0;i++) ans[i]=qy4[i+1];
  qy4[p0]=query(0,p0);
  for(int i=p0+1;i<n;i++) ans[i]=qy4[i-1];
  for(int i=0;i<n;i++) qy4[i]=0;
}
//el
void gunmu(int n){
  for(int i=0;i<n;i++) ans[i]=i;
}
vector<int> perm(int n){
  ans.clear();
  ans.resize(n);
  for(int i=0;i<n;i++) ans[i]=-1;
  if(cas<=3) solve1(n);
  else if(cas<=8) solve2(n);
  else if(cas<=10) solve3(n);
  else if(cas<=12) solve4(n);
  else gunmu(n);
  for(int i=0;i<n;i++) conf[i]=false;
  return ans;
}
