#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int MAXN=3e4+5;
int ql,qr;
void init(int c,int t){
	return;
}
bool check1(int x,int y,int n){
	if(x+1>n-1){
		return true;
	}
	return query(x+1,n-1)==y;
}
bool check2(int x,int y,int n){
	if(!x){
		return true;
	}
	return query(0,x-1)==y;
}
std::vector<int> perm(int n){
	std::vector<int> v,ans(n);
	ql=n,qr=0;
	for(int i=0;i<n;i++){
		int l=0,r=ql-1;
		while(l<r){
			int mid=(l+r)/2;
			if(check1(mid,i,n)){
				r=mid;
			}
			else{
				l=mid+1;
			}
		}
		if(!i){
			ql=qr=l;
			continue;
		}
		if(l<=r&&check1(l,i,n)){
			ans[l]=i;
			for(int j=l+1;j<ql;j++){
				v.push_back(j);
			}
			ql=l;
			continue;
		}
		l=qr+1,r=n-1;
		while(l<r){
			int mid=(l+r+1)/2;
			if(check2(mid,i,n)){
				l=mid;
			}
			else{
				r=mid-1;
			}
		}
		if(l<=r&&check2(l,i,n)){
			ans[l]=i;
			for(int j=qr+1;j<l;j++){
				v.push_back(j);
			}
			qr=l;
			continue;
		}
		ans[*v.begin()]=i;
		v.erase(v.begin());
	}
	return ans;
}
