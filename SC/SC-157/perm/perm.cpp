//100pts
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
void init(int c,int t) {
	return;
}
int fa[N];
int root(int u){return fa[u]==u?u:fa[u]=root(fa[u]);}
void combine(int u,int v){
	int x=root(u),y=root(v);
	if(x==y)	return;
	fa[x]=y;
}
vector<int> perm(int n){
	vector<int> ret(n,-1);
	for(int i=0;i<=n;++i)
		fa[i]=i;
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		if(query(l,mid))
			r=mid;
		else
			l=mid+1;
	}
	ret[l]=0;
	combine(l,l+1);
	for(int i=1;i<n;){
		int q,_l,_r;
		if(query(0,r)>i){
			_l=0;_r=l-1;
			while(_l<_r){
				int mid=(_l+_r)>>1;
				if(query(mid+1,r)>i)
					_l=mid+1;
				else
					_r=mid;
			}
			ret[l=_l]=i;
		}
		else{
			_l=r+1;_r=n-1;
			while(_l<_r){
				int mid=(_l+_r)>>1;
				if(query(l,mid)>i)
					_r=mid;
				else
					_l=mid+1;
			}
			ret[r=_l]=i;
		}
		combine(_l,_l+1);
		q=query(l,r);
		++i;
		for(int j=root(l);j<r&&i<q;j=root(j)){
			ret[j]=i++;
			combine(j,j+1);
		}
	}
	return ret;
}