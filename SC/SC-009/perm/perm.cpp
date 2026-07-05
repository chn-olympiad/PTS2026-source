#include "perm.h"
#include<bits/stdc++.h>

void init(int c, int t) {
    return;
} 
std::vector<int> a; 
std::vector<int> lb;
std::vector<int> used;
std::vector<int> perm(int n) {
	a.resize (n);
	lb.resize (n);
	used.resize (n);
	for (int i=0;i<n;i++) a[i]=lb[i]=used[i]=0;
	a[0]=query (1,n-1);
	a[n-1]=query (0,n-2);
	int l,r,k,mx;
	if (a[0]>a[n-1]) {
		mx=a[0];
		l=1;
		r=n-1;
		k=1;
	}
	else {
		mx=a[n-1];
		l=0;
		r=n-2;
		k=0;
	}
	while (l<r) {
		if (!k) {
			int res=query (l,r-1);
//			std::cout<<"Q "<<l<<" "<<r-1<<"\n";
			if (res<mx) {
				a[r]=res;
				if (a[r]<a[l]) {
					mx=a[l];
					k=1;
					++l;
				}
				else {
					mx=a[r];
					--r;
				}
			}
			else {
				a[r]=-1;
				lb[r]=mx;
				--r;
			}
		}
		else {
			int res=query (l+1,r);
//			std::cout<<"Q "<<l+1<<" "<<r<<"\n";
			if (res<mx) {
				a[l]=res;
				if (a[l]<a[r]) {
					mx=a[r];
					k=0;
					--r;
				}
				else {
					mx=a[l];
					++l;
				}
			}
			else {
				a[l]=-1;
				lb[l]=mx;
				++l;
			}
		}
	}
	std::vector<int> bad;
	for (int i=0;i<n;i++) {
		if (a[i]==-1) bad.push_back (i);
		else used[a[i]]=1;
//		std::cout<<a[i]<<" ";
	}
//	std::cout<<"\n";
	int cur=n-1;
	std::sort (bad.begin (),bad.end (),[] (int x,int y) {
		return lb[x]>lb[y];
	});
	for (int i:bad) {
		while (used[cur]) --cur;
		a[i]=cur;
		used[cur]=1;
	}
	return a;
}