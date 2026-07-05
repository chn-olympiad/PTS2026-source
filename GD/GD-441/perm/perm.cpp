#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int a[30001];
stack<int> b;
int lp,p;
void find(int &l,int &r,int n,int c){
	if(!c){
		int ri=r-1,bi=b.top();
		for(;r<=n;r++){
			p=query(l-1,r-1);
			if(p>lp){
				a[r]=lp;
				for(int j=lp+1;j<p;j++) a[b.top()]=j,b.pop();
				lp=p; 
				return;
			}
			else b.push(r);
		}
		r=ri;
		while(b.top()!=bi) b.pop();
	}
	else{
		int li=l+1,bi=b.top();
		for(;l>=1;l--){
			p=query(l-1,r-1);
			if(p>lp){
				a[l]=lp;
				for(int j=lp+1;j<p;j++) a[b.top()]=j,b.pop();
				lp=p;
				return;
			}
			else b.push(l);
		}
		l=li;
		while(b.top()!=bi) b.pop();
	}
}
void init(int c,int t){
	b.push(-1);
	return;
}
std::vector<int> perm(int n){
	int l=1,r=n;
	while(l!=r){
		int p=query(l-1,(l+r)/2-1);
		if(p>0) r=(l+r)/2;
		else l=(l+r)/2+1;
	}
	a[l]=0;
	lp=1,p=1;
	while(lp!=n){
		if(r!=n) r++,find(l,r,n,0);
		if(r==n+1) r--;
		if(l!=1) l--,find(l,r,n,1);
		if(!l) l++;
	}
	std::vector<int> k;
	for(int i=1;i<=n;i++) k.push_back(a[i]);
	return k;
}
