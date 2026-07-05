#include <bits/stdc++.h>
#include "perm.h"
void init(int c, int t) {
    return;
}
int chart(int l,int r,int sum){
	if(l==r)return r;
	int m=(l+r)/2;
	if(query(0,m)==sum){
		return chart(m+1,r);
	}else{
		return chart(0,m);
	}
}
std::vector<int> perm(int n) {
	std::vector<int>m;
	std::vector<bool>y;
	memset(m,0,sizeof(m));
	memset(y,0,sizeof(y));
	int l=0,r=n-1;
	int f=chart(l,r,0)
	m[f]=0;
	for(int i=0;i<=n;i++){
		l=f;r=f;
		if(l!=0&&r!=n-1){
			if(query(l-1,r)==i+1){
				r++;
				m[r]=i+1;
			}else{
				l--;
				m[l]=i+1;
			}
		}else if(l==0){
			r++;
			m[r]=i+1;
		}else{
			l--;
			m[l]=i+1;
		}
	}
	return m;
}
