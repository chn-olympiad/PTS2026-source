#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
	assert(c>=0&&t>=0);
}
int N,zx[300005];//n<=3e4
inline int qmin(int l,int r){
	if(l==0&&r==N-1)return 0;
	if(l==0)return query(r+1,N-1);
	assert(r==N-1);
	return query(0,l-1);
}
pair<int,int>pi[300005];
vector<int>perm(int n){
	N=n;int w=n;
	for(int i=0;i<n;++i){
		zx[i]=qmin(0,i);
		if(zx[i]==0){
			for(int j=n-1;j>i;--j)zx[j]=qmin(j,n-1);
			w=i;break;
		}
	}
	vector<int>ans(n),v(n);
	for(int i=0;i<n;++i)v[i]=0,ans[i]=-1;
	int t=0;
	for(int i=0;i<=w;++i){
		if(i==0||zx[i]<zx[i-1]){
			ans[i]=zx[i],v[ans[i]]=1;
		}else{
			pi[++t]=make_pair(zx[i],i);
		}
	}
	for(int i=n-1;i>w;--i){
		if(i==n-1||zx[i]<zx[i+1]){
			ans[i]=zx[i],v[ans[i]]=1;
		}else{
			pi[++t]=make_pair(zx[i],i);
		}
	}
	sort(pi+1,pi+t+1);
	int wz=t;
	for(int i=n-1;i>=0;--i)if(!v[i]){
		ans[pi[wz--].second]=i;
	}
	return ans;
}
