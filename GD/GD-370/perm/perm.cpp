#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
void init(int c,int t){return;}
struct node{int pos,v;};
int lg[N];
inline node getl(int l,int r,int R,int v){
	if(r-l<=lg[r-l]){
		for(int i=r;i>=l;i--){
			int u=query(i-1,R-1);
			if(u>v) return {i,u};
		}
	}
	int u=query(r-lg[r-l]-1,R-1);
	if(u>v){
		for(int i=r;i>=l;i--){
			int u=query(i-1,R-1);
			if(u>v) return {i,u};
		}
	}
	int mid,id,val;
	while(l<=r){
		mid=l+r>>1;
		int k=query(mid-1,R-1);
		if(k>v) l=mid+1,id=mid,val=k;
		else r=mid-1;
	}
	return {id,val};
}
inline node getr(int l,int r,int L,int v){
	if(r-l<=lg[r-l]){
		for(int i=l;i<=r;i++){
			int u=query(L-1,i-1);
			if(u>v) return {i,u};
		}
	}
	int u=query(L-1,l+lg[r-l]-1);
	if(u>v){
		for(int i=l;i<=r;i++){
			int u=query(L-1,i-1);
			if(u>v) return {i,u};
		}
	}
	int mid,id,val;
	while(l<=r){
		mid=l+r>>1;
		int k=query(L-1,mid-1);
		if(k>v) r=mid-1,id=mid,val=k;
		else l=mid+1;
	}
	return {id,val};
}
struct Un{
	int fa[N];
	inline void init(){for(int i=0;i<N;i++) fa[i]=i;}
	inline int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
}L,R;
int a[N];
inline void las(int l,int r,int pos){
	for(int i=l;i<=r;i++){
		pos=L.find(pos);
		L.fa[pos]=pos-1;
		R.fa[pos]=pos+1;
		a[pos]=i;
	}
}
inline void ras(int l,int r,int pos){
	for(int i=l;i<=r;i++){
		pos=R.find(pos);
		L.fa[pos]=pos-1;
		R.fa[pos]=pos+1;
		a[pos]=i;
	}
}
std::vector<int> perm(int n){
	lg[0]=1;for(int i=1;i<=n;i++) lg[i]=lg[i>>1]+1;
	for(int i=1;i<=n;i++) a[i]=-1;
	L.init();R.init();
	int l=getr(1,n,1,0).pos,r;
	r=l;a[l]=0;las(0,0,l);
	int i= l==1?1:query(0,r-1);
	for(int k=1;k<i;){node u=getl(1,l-1,r,k);l=u.pos;ras(k,u.v-1,l);k=u.v;}
	
	int op=1;
	while(i<n)
		if(op&1){
			int k=query(l-1,n-1);
			while(i<k){
				node u=getr(r+1,n,l,i);
				las(i,u.v-1,r=u.pos);
				i=u.v;
			}
			op^=1;
		}else{
			int k=query(0,r-1);
			while(i<k){
				node u=getl(1,l-1,r,i);
				ras(i,u.v-1,l=u.pos);
				i=u.v;
			}
			op^=1;
		}
	vector<int> v;
	for(int i=1;i<=n;i++) v.push_back(a[i]);
	return v;
}
//grader.cpp -o perm -std=gnu++14 -O2 -static
