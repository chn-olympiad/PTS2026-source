#include "perm.h"

using namespace std;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
	int a[30005],vis[30005],p,l,r,lx,rx,op;
	for(int i=0;i<=n;i++) a[i]=vis[i]=0;
	vector<int> v;
	if(n==1) {
		v.emplace_back(0);
		return v;
	}
	l=0;
	r=p=n-1;
	lx=query(1,n-1);
	rx=query(0,n-2);
	a[l]=lx;
	a[r]=rx;
	vis[lx]=vis[rx]=1;
	if(lx>rx) {
		op=0;
		++l;
	} else {
		op=1;
		--r;
	}
	for(int i=1;i<=n-2;i++) {
		if(op==0) {
			lx=query(l+1,r);
			if(vis[lx]) {
				while(vis[p]) --p;
				lx=p;
			}
			vis[lx]=1;
			a[l]=lx;
		} else {
			rx=query(l,r-1);
			if(vis[rx]) {
				while(vis[p]) --p;
				rx=p;
			}
			vis[rx]=1;
			a[r]=rx;
		}
		if(lx>rx) {
			op=0;
			++l;
		} else {
			op=1;
			--r;
		}
	}
	for(int i=0;i<n;i++) v.emplace_back(a[i]);
	return v;
}
//ÓÎ¼Ç£ºhttps://www.luogu.com.cn/article/1f0mcsi5
//Day1 8+0+12,how to be alive???(deleted) 
//start writing at 9:16
//passed samples at 9:56
