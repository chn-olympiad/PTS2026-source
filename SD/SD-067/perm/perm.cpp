#include "perm.h"
#include <cstdio>
#include <iostream>
#include <vector>
#include <stack>
void init(int c, int t) {
	return ;
}
std :: vector<int> perm(int n) {
	std :: vector<int> G(n);
	int l=0, r=n-1;
	while(l<r) {
		int mid=l+r>>1;
		if(query(l, mid))
			r=mid;
		else
			l=mid+1;
	}
	G[l]=0;
	int wl=l, wr=r, q=1;
	std :: stack<int> stk;
	for(int i=1; i<n; ++i) {
		if(i<q) {
			G[stk.top()]=i, stk.pop();
			continue;
		}
		if(query(0, wr)<=i) {
			l=wr+1, r=n-1;
			while(l<r) {
				int mid=l+r>>1;
				if(query(wl, mid)>i)
					r=mid;
				else
					l=mid+1;
			}
			for(int j=wr+1; j<r; ++j)
				stk.push(j);
			q=query(wl, wr=r), G[r]=i;
		}
		else {
			l=0, r=wl-1;
			while(l<r) {
				int mid=l+r+1>>1;
				if(query(mid, wr)>i)
					l=mid;
				else
					r=mid-1;
			}
			for(int j=l+1; j<wl; ++j)
				stk.push(j);
			q=query(wl=l, wr), G[l]=i;
		}
	}
	return G;
}
