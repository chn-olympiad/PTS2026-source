#include "perm.h"
#include<bits/stdc++.h>
//#include "grader.cpp"
using namespace std;
void init(int c, int t) {
    return;
}
const int N = 30005; 
int lv[N][2],ls,rv[N][2],rs,stc[N],top; 
vector<int> perm(int n) {
	vector<int> vc(n);
	int lx = n,x,zp = -1;
	ls = rs = 0;
	for(int i = 1;i<n;i++){
		x = query(i,n-1);
		if(x!=lx){
			if(!x){
				zp = i-1;
				break;
			} 
			lv[++ls][0] = x;
			lv[ls][1] = i-1;
			vc[i-1] = x;
			lx = x;
		}
	}
	if(zp==-1)zp = n-1;
	lx = n;
	for(int i = n-2;i>=zp;i--){
		x = query(0,i);
		if(x!=lx){
			rv[++rs][0] = x;
			rv[rs][1] = i+1;
			vc[i+1] = x;
			lx = x;
		}
	}
	int np,nx,l = zp,r = zp;
	rv[0][0] = lv[0][0] = n;
	x = 0;
	while(ls||rs){
		if(lv[ls][0]<rv[rs][0]){
			nx = lv[ls][0];
			np = lv[ls--][1];
		}else{
			nx = rv[rs][0];
			np = rv[rs--][1];
		}
		for(int i = x+1;i<nx;i++){
//			assert(top);
			vc[stc[top--]] = i;
		}
		if(np<l){
			for(int i = l-1;i>np;i--)stc[++top] = i;
			l = np;
		}else{
			for(int i = r+1;i<np;i++)stc[++top] = i;
			r = np;
		}
		x = nx;
	}
//	assert(l==0&&r==n-1);
	for(int i = x+1;i<n;i++){
//		assert(top);
		vc[stc[top--]] = i;
	}
    return vc;
}
