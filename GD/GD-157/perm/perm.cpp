#include <bits/stdc++.h>
#include "perm.h"

#define N (int)(3e4+10)

int id,T;
int n;
int p[N];

std::vector<int>ans;

void init(int c, int t){
//	freopen("perm.in","r",stdin);
//	freopen("perm.out","w",stdout);
	id=c;T=t;
    return;
}

std::vector<int> perm(int n){
//	freopen("perm.in","r",stdin);
//	freopen("perm.out","w",stdout);
	int l=0,r=n-1;
//	while(l<=r){
//		int mid=(l+r)/2;
//		int lv=query(l,mid);
//		if(lv!=0) r=mid;
//		else l=mid+1;
//		if(l==r) break;
//	}
	int zpos=0;
//	if(l>r){
//		for(int i=r;i<=l;++i){
//			int val=query(i,i);
//			if(val!=0){
//				p[i]=0;
//				zpos=i;
//				break;
//			}
//		}
//	}
//	else if(l==r) p[l]=0,zpos=l;
	for(int i=l;i<=r;++i){
		if(query(i,i)!=0){
			zpos=i;
			p[i]=0;
		}
	}
	p[n-1]=query(0,n-2);
	p[0]=query(1,n-1);
	int lv=query(0,zpos);
	int rv=query(zpos,n-1);
	int cnt=3;
	l=0,r=n-1;
	while(cnt<n){
		while(lv<=rv&&zpos<=r){
			--r;
			if(zpos>r) break;
			int nrv=query(zpos,r);
			if(nrv<rv) p[r+1]=nrv,++cnt;
			rv=nrv;
		}
		if(r<=zpos) zpos=n-1;
		if(l<=zpos&&l>=0&&zpos<=n-1) lv=query(l,zpos);
		else break;
		while(rv<=lv&&l<=zpos){
			++l;
			if(l>zpos) break;
			int nlv=query(l,zpos);
			if(nlv<lv) p[l-1]=nlv,++cnt;
			lv=nlv;
		}
		if(l>=zpos) zpos=0;
		if(zpos<=r&&zpos>=0&&r<=n-1) rv=query(zpos,r);
		else break;
	}
	ans.clear();
	for(int i=0;i<n;++i) ans.push_back(p[i]);
	return ans;
}
