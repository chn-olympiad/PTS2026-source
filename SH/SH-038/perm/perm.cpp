#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
void init(int c,int t) {
	return;
}
int query(int l,int r);
map<pii,int> m,M;
inline int gt(int l,int r,int k=-1){
	if(l>r) return 0;
	pii w=(pii){l,r},W=(pii){r,l};
	if(m.find(w)!=m.end()) return m[w];
	if(~k){
		map<pii,int>::iterator e=m.lower_bound(w);
		if(e!=m.end()&&e->first.first==l&&e->second<=k) return 0;
		e=M.upper_bound(W);
		if(e!=M.begin()){--e;if(e->first.first==r&&e->second<=k) return 0;}
	}
	return M[W]=m[w]=query(l,r);
}
inline bool chk(int l,int r,int k){
	if(l>r) return 1;
	pii w=(pii){l,r},W=(pii){r,l};
	if(m.find(w)!=m.end()) return 1;
	map<pii,int>::iterator e=m.lower_bound(w);
	if(e!=m.end()&&e->first.first==l&&e->second<=k) return 1;
	e=M.upper_bound(W);
	if(e!=M.begin()){--e;if(e->first.first==r&&e->second<=k) return 1;}
	return 0;
}
int s;
vector<int> v;
int L[30009],R[30009];
inline void upd(int x,int k){
	v[x]=k;
	if(~L[x]) R[L[x]]=R[x];
	if(~R[x]) L[R[x]]=L[x];
}
vector<int> perm(int n) {
	m.clear(),M.clear();
	v.clear(),v.resize(n);
	for(int i=0;i<n;++i) L[i]=i-1,R[i]=(i==n-1?-1:i+1);
	int l=0,r=n-1,mid;
	while(l<r){
		mid=(l+r)>>1;
		if((l==0||r!=n-1)?!gt(l,mid):gt(mid+1,r)) l=mid+1;
		else r=mid;
	}
	upd(l,0),s=l;
	r=l;
	for(int i=1;i<n;++i){
		int u=0,v=l-1;
		if(chk(l,n-1,i)?(gt(l,n-1,i)>i):chk(0,r,i)?(gt(0,r,i)<=i):n-r<=l+1?(gt(0,r,i)<=i):(gt(l,n-1,i)>i)){
			u=r+1,v=n-1;
			while(u<v){
				mid=(u+v)>>1;
				if(gt(l,mid,i)<=i) u=mid+1;
				else v=mid;
			}
			r=u,upd(u,i);
			if(gt(l,u)!=i+1){
				for(int j=L[u],k=gt(l,u)-1;k>i;--k,j=L[j]) upd(j,k);
				i=gt(l,u)-1;
			}
		}
		else{
			while(u<v){
				mid=(u+v+1)>>1;
				if(gt(mid,r,i)<=i) v=mid-1;
				else u=mid;
			}
			l=u,upd(u,i);
			if(gt(u,r)!=i+1){
				for(int j=R[u],k=gt(u,r)-1;k>i;--k,j=R[j]) upd(j,k);
				i=gt(u,r)-1;
			}
		}
	}
	return v;
}