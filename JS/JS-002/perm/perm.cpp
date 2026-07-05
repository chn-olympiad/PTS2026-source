#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){return;}
int Query(int l,int r){
	if(l<=r) return query(l,r);
	else return 30001;
}
int n;
int a[30005];
set<int> se;
int Get(int x){
	int res=*se.lower_bound(x);
	se.erase(res);
	return res;
}
std::vector<int> perm(int N){
	n=N;
	se.clear();
	for(int i=0;i<n;++i) se.insert(i);
	int l=0,r=n-1;
	int vl=Query(1,n-1);
	int vr=Query(0,n-2);
	a[l]=Get(vl);
	a[r]=Get(vr);
	for(int J=1;J<=n-1;++J){
		// cerr<<l<<" "<<r<<"\n";
		if(vl>vr){
			++l;if(J==n-1) break;
			vl=Query(l+1,n-1);
			a[l]=*se.lower_bound(vl);
			se.erase(a[l]);
		}else{
			--r;if(J==n-1) break;
			vr=query(0,r-1);
			a[r]=*se.lower_bound(vr);
			se.erase(a[r]);
		}
	}
	vector<int> vc;
	for(int i=0;i<n;++i) vc.push_back(a[i]);
	return vc;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/