#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4;
int C,T,pr[N+5],hr[N+5],p[N+5],q[N+5],cnt;
void init(int c,int t){
  C=c,T=t;
}
struct no{
  int lim,id;
  friend bool operator<(no a,no b){
  return a.lim>b.lim;
  }
}tr[N+5];
vector<int> perm(int n){
  int nr=n-1;pr[n]=n;hr[1]=n;
  memset(pr,0,sizeof(pr));
  memset(hr,0,sizeof(hr));
  memset(q,0,sizeof(q));
  for(int i=1;i<=n;i++)p[i]=-1;
  while(nr>=1){
  int x=query(0,nr-1);
  pr[nr]=x;
  if(x==0)break;
  nr--;
  }
  for(int i=nr+1;i>=2;i--)
  hr[i]=query(i-1,n-1);
  p[nr+1]=0;q[0]=1;cnt=0;
  for(int i=nr+2;i<=n;i++)
  if(pr[i]!=pr[i-1])p[i]=pr[i-1],q[pr[i-1]]=1;
  else {cnt++;tr[cnt].id=i,tr[cnt].lim=pr[i-1];}
  for(int i=nr;i>=1;i--)
  if(hr[i]!=hr[i+1])p[i]=hr[i+1],q[hr[i+1]]=1;
  else {cnt++;tr[cnt].id=i,tr[cnt].lim=hr[i+1];}
  
 sort(tr+1,tr+cnt+1);
 for(int i=1,j=n-1;i<=cnt;i++){
 while(j&&q[j]==1)j--;
 p[tr[i].id]=j;q[j]=1;
 }
 vector<int>ans;ans.clear();
 for(int i=1;i<=n;i++)
 ans.emplace_back(p[i]);
 //for(int i=1;i<=n;i++)cerr<<p[i]<<" ";
 //cerr<<"\n";
 return ans;
}
