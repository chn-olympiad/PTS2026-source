//xiangaoxinsanchu xiaozizhuo SN-0047
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int id,T;
void init(int c,int t){id=c,T=t;}
std::vector<int> perm(int n){
	int l,r,numr,numl;
	vector<int> a(n,-1),vis(n,0);
	set<int> q;
	q.clear();
	if(n==1)	a[0]=0;
	else{
		a[0]=query(1,n-1),a[n-1]=query(0,n-2);
		l=1,r=n-2,numl=a[0],numr=a[n-1];
	}
	if(n>=3)while(1){
		int tl=l,tr=r;
		if(numl<numr){
			tr--;
			int tmpr;
			while(1){
				tmpr=query(tl-1,tr);
				if(tmpr!=numr)	a[tr+1]=numr=tmpr;
				if(numr<numl)	break;
				tr--;
				if(tr<tl-1)	break;
			}
			if(tr<tl)	break;
		}
		else{
			tl++;
			int tmpl;
			while(1){
				tmpl=query(tl,tr+1);
				if(tmpl!=numl)	a[tl-1]=numl=tmpl;
				if(numl<numr)	break;
				tl++;
				if(tl>tr+1)	break;
			}
			if(tl>tr)	break;
		}
		l=tl,r=tr,numl=a[tl-1],numr=a[tr+1];
	}
	for(int i=0;i<=n-1;i++){
		if(a[i]!=-1)	vis[a[i]]=1;
	}
	for(int i=0;i<=n-1;i++){
		if(!vis[i])	q.insert(i);
	}
	l=0;
	while(1){
		if(a[l]==0)	break;
		int pl=l;l++;
		while(a[l]==-1)	l++;
		for(int i=pl+1;i<=l-1;i++)	a[i]=*q.lower_bound(a[pl]),q.erase(a[i]);
	}
	r=n-1;
	while(1){
		if(a[r]==0)	break;
		int pr=r;r--;
		while(a[r]==-1)	r--;
		for(int i=r+1;i<=pr-1;i++)	a[i]=*q.lower_bound(a[pr]),q.erase(a[i]);
	}
	return a;
}
