#include<bits/stdc++.h>
#include"perm.h"
#define rep(i,j,k) for(int i=(j);i<=(k);++i)
#define dwn(i,j,k) for(int i=(j);i>=(k);--i)
using namespace std;
void init(int c,int t){}
int fd1(int x,int val){
	int l=0,r=x,ans;
	while(l<=r){
		int mid=l+r>>1;
		if(query(mid,x)<=val)r=mid-1;
		else l=mid+1,ans=mid;
	}return ans;
}int fd2(int x,int val,int n){
	int l=x,r=n-1,ans;
	while(l<=r){
		int mid=l+r>>1;
		if(query(x,mid)<=val)l=mid+1;
		else r=mid-1,ans=mid;
	}return ans;
}vector<int>perm(int n){
	int L=0,R=n-1,ans=0;
	vector<int>res(n,-1);multiset<int>rest;
	rep(i,0,n-1)rest.emplace(i);
	while(L<R){
		int mid=L+R>>1;
		if(!query(L,mid))L=mid+1,ans=mid+1;
		else R=mid,ans=mid;
	}L=ans,R=ans,res[ans]=0,rest.erase(rest.lower_bound(ans));
	rep(i,1,n-1){
		if(query(L,R)>i){
			auto w=rest.lower_bound(L);
			res[*w]=i,rest.erase(w);
			continue;
		}if(query(L,n-1)<=i){
			int id=fd1(R,i);
			L=id,res[id]=i,rest.erase(rest.lower_bound(id));
		}else{
			int id=fd2(L,i,n);
			R=id,res[id]=i,rest.erase(rest.lower_bound(id));
		}
	}return res;
}
