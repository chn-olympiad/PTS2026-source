#include<bits/stdc++.h>
#include "perm.h"
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define _rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;

void ckmin(int& x,int y){x=min(x,y);}
void ckmax(int& x,int y){x=max(x,y);}

void init(int c,int t){return ;}

vector<int> perm(int n){
	vector<int> a(n);
	rep(o,0,n-1) a[o]=-1;
	
	vector<int> is(n);
	rep(o,0,n-1) is[o]=-1;
	
	int l,r=n-1,res=n,pos0;
	
	while(r && res){
		r--;
		int cur=query(0,r);
		if(cur!=res) a[r+1]=cur,is[cur]=r+1,res=cur;
	}
	
	pos0=(res?0:r+1);
	
	l=pos0,res=query(pos0,n-1);
	while(l){
		l--;
		int cur=(!l?n:query(l,n-1));
		if(cur!=res) a[l]=res,is[res]=l,res=cur;
	}
	
	set<int> s;
	rep(o,0,n-1) if(a[o]==-1) s.insert(o);
	
	l=pos0,r=pos0;
	rep(o,1,n-1){
		if(is[o]==-1){
			auto t=s.lower_bound(l);
			a[*t]=o,s.erase(t);
		}else ckmin(l,is[o]),ckmax(r,is[o]);
	}
	
	return a;
}
