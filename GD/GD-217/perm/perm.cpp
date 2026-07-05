#include<bits/stdc++.h> 
#include "perm.h"
const int N=3e5+5;
using namespace std;
void init(int c, int t) {
	return;
}
vector<int>ans;
int a[N],v[N],js;
int vis[N],mx;
void down() {
	while(vis[mx]) mx--;
} 
std::vector<int> perm(int n) {
	a[0]=v[0]=query(1,n-1);
	a[n-1]=v[n-1]=query(0,n-2);
	for(int i=0;i<n;i++) vis[i]=0;
	mx=n-1;
	vis[a[0]]=vis[a[n-1]]=1;
	down();
	int l=1,r=n-2,k=n-2,res=-1;
	while(k--) {
		if(v[l-1]<v[r+1]) {
			res=query(0,r-1);
			if(res==v[r+1]) a[r]=mx,v[r]=v[r+1];
			else v[r]=a[r]=res;
			vis[a[r]]=1;
			down();
			r--;
		}
		else if(v[l-1]>v[r+1]) {
			res=query(l+1,n-1);
			if(res==v[l-1]) a[l]=mx,v[l]=v[l-1];
			else v[l]=a[l]=res;
			vis[a[l]]=1;
			down();
			l++;
		}
	}
	ans.clear();
	for(int i=0;i<n;i++) ans.push_back(a[i]);
	return ans;
}
