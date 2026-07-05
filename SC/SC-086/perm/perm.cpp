#include<bits/stdc++.h>
#include "perm.h"
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define dep(i,r,l) for(int i=(r);i>=(l);--i)
using namespace std;
vector<int> a,l,r;
int m;

void init(int c,int t){return ;}

#define val(x,y) min(l[y],r[x])

void solve(int x,int y,int w,int d){
	if(d>m) return ;
	if(w>d) rep(i,x,y) if(a[i]==-1){a[i]=d,solve(x,y,w,d+1);return;}
	dep(i,x-1,0) if(val(i,y)!=w){a[i]=d,solve(i,y,val(i,y),d+1);return ;}
	rep(i,y+1,m) if(val(x,i)!=w){a[i]=d,solve(x,i,val(x,i),d+1);return ;}
}

vector<int> perm(int n){
	m=n-1;
	a.resize(n),l.resize(n),r.resize(n);
	rep(i,0,m) a[i]=-1,l[i]=r[i]=0;
	int f=m;
	l[m]=r[0]=n;
	dep(i,m-1,0){
		l[i]=query(0,i);
		if(l[i]==0) break;
		f=i;
	}
	rep(i,1,f) r[i]=query(i,m);
	rep(w,0,m) if(val(w,w)==1){a[w]=0;solve(w,w,1,1);break;}
	return a;
}
/*
排列的mex(l,r)=min(mex(0,r),mex(l,n))
原神，后面忘了
*/