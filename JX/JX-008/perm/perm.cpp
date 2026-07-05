#include "perm.h"
#include<map>
#include<iostream>
using namespace std;
const signed N=200005;
int TID;
void init(int c,int t){
  TID=c;
  return;
}
int id(int x,int y){return x*30005+y;}
map<int,int> mp;
int Guess(int l,int r){
  if(mp.find(id(l,r))!=mp.end())return mp[id(l,r)];
  return mp[id(l,r)]=query(l,r);
}
vector<int> ans;
int nxt[N];
int get(int x){return ans[nxt[x]]==-1?nxt[x]:nxt[x]=get(nxt[x]);}
std::vector<int> perm(int n){
  while(!ans.empty())ans.pop_back();
  mp.clear();
  for(int i=0;i<n;i++)ans.push_back(-1),nxt[i]=i+1;
  int mi=n,mx=-1,pos0;
  for(int x=0;x<n;x++){
    int l=0,r=n-1;
    if(mx==-1){
      while(l<r){
	int mid=l+r>>1;
	if(Guess(min(l,mi),max(mid,mx))<=x)l=mid+1;
	else r=mid;
      }
      ans[l]=x,mi=mx=pos0=l;
      continue;
    }
    if(TID!=11&&TID!=12)if(Guess(mi,mx)>x){ans[get(mi)]=x;continue;}
    bool fl1=mp.find(id(0,mx))!=mp.end(),fl2=mp.find(id(mi,n-1))!=mp.end(),fl;
    if(fl1)fl=Guess(0,mx)<=x;
    else if(fl2)fl=Guess(mi,n-1)>x;
    else fl=pos0>=n/2?Guess(0,mx)<=x:Guess(mi,n-1)>x;
    if(TID==11||TID==12){
      if(fl)l=mx+1;
      else l=mi-1;
      ans[l]=x,mi=min(mi,l),mx=max(mx,l);
      continue;
    }
    if(fl){
      l=mx;
      while(1){
	bool flag=0;
	for(int len=1;len<=n*2;len<<=1){
	  int r=l+len;
	  if(r>=n-1){l=l+(len>>1);flag|=len==1;break;}
	  if(Guess(mi,max(mx,r))>x){l=l+(len>>1);flag|=len==1;break;}
	}
	if(flag)break;
      }
      l++;
      // cerr<<l<<'\n';
    }else{
      r=mi;
      while(1){
	bool flag=0;
	for(int len=1;len<=n*2;len<<=1){
	  int l=r-len;
	  if(l<=0){r=r-(len>>1);flag|=len==1;break;}
	  if(Guess(min(mi,l),mx)>x){r=r-(len>>1);flag|=len==1;break;}
	}
	if(flag)break;
      }
      r--;
      l=r;
    }
    ans[l]=x,mi=min(mi,l),mx=max(mx,l);
  }
  // for(int i=0;i<n;i++)cerr<<ans[i]<<' ';cerr<<'\n';
  return ans;
}
