#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
namespace {
	int TID,T;
}
void init(int c,int t) {
	TID=c,T=t;
	return ;
}
std::vector<int> perm(int n) {
	vector<int> p(n,-1);
	vector<char> used(n,0);
	int i,l,r,lsl,lsr,ls,gt,cur;
	p[0]=query(1,n-1);
	p[n-1]=query(0,n-2);
	lsl=p[0],lsr=p[n-1];
	used[p[0]]=used[p[n-1]]=1;
	if(p[0]>p[n-1]) l=1,r=n-1,ls=0;
	else l=0,r=n-2,ls=1;
	for(i=3,cur=n-1;i<=n;++i) {
		if(ls==0) {
			gt=query(l+1,r);
			if(gt==lsl) {
				while(used[cur]) --cur;
				used[cur]=1,p[l]=cur;
			} else {
				used[gt]=1,p[l]=gt,lsl=gt;
			}
			if(lsl>lsr) ++l,ls=0;
			else --r,ls=1;
		} else {
			gt=query(l,r-1);
			if(gt==lsr) {
				while(used[cur]) --cur;
				used[cur]=1,p[r]=cur;
			} else {
				used[gt]=1,p[r]=gt,lsr=gt;
			}
			if(lsl>lsr) ++l,ls=0;
			else --r,ls=1;
		}
	}
	return p;
}