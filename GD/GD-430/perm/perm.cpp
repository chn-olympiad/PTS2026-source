#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
	return;
}
int mn;
int find(int l,int r,int num,int stt,bool flag) {
	int now=-1;
	mn=1e9;
	while(l<=r) {
		int mid=(l+r)/2;
		if(flag) {
			int awa=query(mid-1,stt-1);
			if(awa>num) l=mid+1,now=mid,mn=min(mn,awa);
			else r=mid-1;
		} else {
			int awa=query(stt-1,mid-1);
			if(awa>num) r=mid-1,now=mid,mn=min(mn,awa);
			else l=mid+1;
		}
	}
	return now;
}
vector<int> perm(int n) {
	int ans[50005];
	vector<int>ky;
	for(int i=1; i<=n; i++) ans[i]=-1;
	int l,r,now=0;
	l=r=find(1,n,0,1,0),ans[l]=0;
	while(l>=1&&r<=n&&now<n-1) {
		int xb=find(1,l-1,now+1,r,1);
		if(xb==-1) {
			xb=find(r+1,n,now+1,l,0);
			if(xb==-1) ans[ky.back()]=++now,ky.pop_back();
			else {
				int oo=xb-1;
				while(ans[oo]==-1) ky.push_back(oo),oo--;
				r=xb,ans[r]=++now;
				for(int i=now+1; i<mn; i++) ans[ky.back()]=i,ky.pop_back();
				now=mn-1;
			}
		} else {
			int oo=xb+1;
			while(ans[oo]==-1) ky.push_back(oo),oo++;
			l=xb,ans[l]=++now;
			for(int i=now+1; i<mn; i++) ans[ky.back()]=i,ky.pop_back();
			now=mn-1;
		}
	}
	vector<int>aaaa;
	for(int i=1; i<=n; i++) aaaa.push_back(ans[i]);
	return aaaa;
}
