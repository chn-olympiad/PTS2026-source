#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int ID,int Ca){
	return;
}
int n;
int _query(int l,int r){
	if(l==0&&r==n-1) return n;
	return query(l,r);
}
vector<int>res,pre,suf,vis,val;
vector<pair<int,int> >p;
std::vector<int> perm(int N){
	n=N,res.assign(n,-1),pre.assign(n,-1),suf.assign(n,-1),vis.assign(n,0);
	int la=n,pos=0;
	for(int i=n-1;i>=0;i--){
		int tmp=_query(0,i);
		pre[i]=tmp;
		if(tmp!=la) res[i+1]=tmp,la=tmp;
		if(tmp==0){pos=i+1;break;}
	}
	res[pos]=0,la=n;
	for(int i=0;i<=pos;i++){
		int tmp=_query(i,n-1);
		suf[i]=tmp;
		if(tmp!=la) res[i-1]=tmp,la=tmp;
	}
	p.clear(),val.clear();
	for(int i=0;i<n;i++) if(res[i]!=-1) vis[res[i]]=1,p.emplace_back(res[i],i);
	for(int i=n-1;i>=0;i--) if(!vis[i]) val.emplace_back(i);
	sort(p.begin(),p.end());
	int l=pos,r=pos;
	for(auto x:p){
		while(l>x.second){
			l--;
			if(l!=x.second) res[l]=val.back(),val.pop_back();
		}
		while(r<x.second){
			r++;
			if(r!=x.second) res[r]=val.back(),val.pop_back();
		}
	}
	return res;
}