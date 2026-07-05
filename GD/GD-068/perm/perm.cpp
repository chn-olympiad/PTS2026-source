#include "perm.h"

void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
	std::vector<int>a(n,-1);
	int L=0,R=n-1,p;
	while(L<=R) {
		int mid=L+R>>1;
		if(query(0,mid)>0) {
			R=mid-1;
			p=mid;
		}
		else L=mid+1;
	}
	a[p]=0;
	int l=p,r=p;
	for(int x=1;x<n;++x)
		if(l==0&&r==n-1) {
			p=0;
			for(int y=x;y<n;++y) {
				while(a[p]!=-1) ++p;
				a[p]=y;
			}
			break;
		}
		else if(query(0,r)==x) {
			L=r+1,R=n-1;
			while(L<=R) {
				int mid=L+R>>1;
				if(query(l,mid)==x) L=mid+1;
				else {
					R=mid-1;
					p=mid;
				}
			}
			a[r=p]=x;
		}
		else if(query(l,n-1)==x) {
			L=0,R=l-1;
			while(L<=R) {
				int mid=L+R>>1;
				if(query(mid,r)==x) R=mid-1;
				else {
					L=mid+1;
					p=mid;
				}
			}
			a[l=p]=x;
		}
		else for(int i=l;i<=r;++i)
			if(a[i]==-1) {
				a[i]=x;
				break;
			}
    return a;
}
