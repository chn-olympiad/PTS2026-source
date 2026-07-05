#include"perm.h"
#include<bits/stdc++.h>
const int N=3e4;
using namespace std;
int c,t,nxt[N+5],ans[N+5],le[N+5],ri[N+5];
void realinit(int a,int b){
	c=a;t=b;
}
void init(int c,int t){
	realinit(c,t);
}
int cnt;
int qit(int l,int r,int n){
    if(l<0||r>n-1||l>r){
    	return 0;
    }
	if(le[r]==-1){
		le[r]=query(0,r);
	}
	if(ri[l]==-1){
		ri[l]=query(l,n-1);
	}
	int ans=min(le[r],ri[l]);
	return ans;
}
int getit(int x){
	return ans[x]==-1?x:nxt[x]=getit(nxt[x]);
}
void pushit(int l,int _,int x){
	for(int i=l,j=_+1;j<x;j++){
		i=getit(i);
		ans[i]=j;
	}
}
vector<int> perm(int n){
	for(int i=0;i<n;i++){
		nxt[i]=i+1;
		ans[i]=le[i]=ri[i]=-1;
	}
	le[n-1]=ri[0]=n;
	int l,r,d=0,a,_;
	l=0;
	while(qit(++l,n-1,n)>0);
	l--;
	a=qit(0,l,n);
	for(int i=0;i<l;i++){
		le[i]=0;
	}
	for(int i=l+1;i<n;i++){
		ri[i]=0;
	}
	ans[l]=0;
	if(a==1){
		d=1;
		a=qit(l,n-1,n);
	}
	r=l;
	ans[l]=0;
	_=1;
	while(l>0||r<n-1){
		int x;
		if(d){
			r++;
			if(r>n-1) break;
			x=qit(l,r,n);
			if(x>_){
				ans[r]=_;
				pushit(l,_,x);
				_=x;
			}
			if(x==a){
				d=0;
				a=qit(0,r,n);
			}
		}
		else{
			l--;
			if(l<0) break;
			x=qit(l,r,n);
			if(x>_){
				ans[l]=_;
				pushit(l,_,x);
				_=x;
			}
			if(x==a){
				d=1;
				a=qit(l,n-1,n);
			}
		}
	}
	vector<int> oo;
	for(int i=0;i<n;i++){
		oo.push_back(ans[i]);
	}
	return oo;
}
