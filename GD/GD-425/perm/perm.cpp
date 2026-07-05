#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t){
	return;
}
int N;
map <int,int> mp;
int ask(int l,int r){
	if (mp[l*N+r]) return mp[l*N+r];
	return mp[l*N+r]=query(l,r);
}
std::vector<int> perm(int n){
	mp.clear();
	vector <int> ans(n);
	for (int i=0;i<n;++i) ans[i]=-1;
	int l,r,x,y;N=n;
	l=0,r=n-1;
	while (l<=r){
		int mid=(l+r)/2;
		if (ask(l,mid)) r=mid-1;
		else l=mid+1;
	}
	x=y=l;
	ans[l]=0;
	int i=1;
	for (;i<n;++i){
		int idx=0;
		if (x==0) l=1,r=y+1;
		else if (y==n-1) idx=1,l=0,r=x-1;
		else if (ask(0,y)>i) idx=1,l=0,r=x-1;
		else l=y+1,r=n-1;
		while (l<=r){
			int mid=(l+r+idx)/2;
			if (ask(min(mid,x),max(mid,y))>i){
				if (idx) l=mid+1; 
				else r=mid-1;
			}else{
				if (idx) r=mid-1;
				else l=mid+1;
			}
		}
		if (idx) l=r;
		ans[l]=i;
		x=min(x,l);
		y=max(y,l);
		for (int j=x;j<=y&&ask(x,y)>i+1;++j)
			if (ans[j]==-1) ans[j]=++i;
	}
	return ans;
}
