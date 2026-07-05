#include <bits/stdc++.h>
#include "perm.h" 
using namespace std;
void init(int c,int t){
	return;
}
vector<int> perm(int n){
	vector<int>ans(n),last(n),next(n);
	for(auto &i:ans)i=-1;
	for(int i=0;i<n;i++){
		last[i]=i-1;
		next[i]=i+1;
	} 
	int l=0,r=n-1;
	while(l<r){
		int mid=l+r>>1;
		if(query(l,mid))r=mid;
		else l=mid+1;
	}
	ans[l]=0;
	int c=1,ask;
	while(c<n){
		ask=query(l,n-1);
		if(ask>=c+1){
			int cl=r+1,cr=n-1;
			while(1){
				int mid=cl+cr>>1;
				ask=query(l,mid);
				if(cl>=cr)break;
				if(ask>=c+1){
					cr=mid;
				}
				else if(ask<c+1){
					cl=mid+1;
				}
			}
			ans[cr]=(c++);
			for(int i=cr-1;;i=last[i]){
				if(c==ask)break;
				if(ans[i]==-1)ans[i]=(c++),next[last[i]]=next[i],last[next[i]]=last[i];
			}
			r=cr;
		}
		else{
			int cl=0,cr=l-1;
			ask=c+1;
			while(1){
				int mid=cl+cr+1>>1;
				ask=query(mid,r); 
				if(cl>=cr)break;
				if(ask>=c+1){
					cl=mid;
				}
				else if(ask<c+1){
					cr=mid-1;
				}
			}
			ans[cr]=(c++);
			for(int i=cr+1;;i=next[i]){
				if(c==ask)break;
				if(ans[i]==-1)ans[i]=(c++),next[last[i]]=next[i],last[next[i]]=last[i];
			}
			l=cr;
		}
	}
	return ans;
}
