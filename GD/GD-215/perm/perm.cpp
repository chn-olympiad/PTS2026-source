#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
}

vector<int> perm(int n) {
	vector<bool>hv(n);
	vector<int>ans(n,-1);
	int p=n-3,mp=n-1,zp=0;
	ans[n-1]=query(0,n-2);
	for(int i=0;i<n;++i)hv[i]=1;
	while(1){
		int k=query(0,p);
		if(k!=ans[mp]){
			ans[p+1]=k;
			mp=p+1;
		}
		if(k==0){
			zp=p+1;
			break;
		}
		--p;
	}
	ans[0]=query(1,n-1);
	p=2,mp=0;
	while(1){
		if(p>zp)break;
		int k=query(p,n-1);
		if(k!=ans[mp]){
			ans[p-1]=k;
			mp=p-1;
		}
		++p;
	}
	for(int i=0;i<n;++i)if(ans[i]!=-1)hv[ans[i]]=0;
	stack<int>s;
	for(int i=0;i<n;++i)if(hv[i])s.push(i);
	int l=0,r=n-1;
	while(ans[l]!=-1)++l;
	while(ans[r]!=-1)--r;
	while(l<r){
		if(ans[l-1]<ans[r+1]){
			ans[r]=s.top();
			s.pop();
			--r;
			while(ans[r]!=-1)--r;
		}else{
			ans[l]=s.top();
			s.pop();
			++l;
			while(ans[l]!=-1)++l;
		}
	}
	if(l==r&&ans[l]==-1)ans[l]=s.top();
	return ans;
}
