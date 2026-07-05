#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int ask[N],ans[N],op;
int find0(int l,int r){
	if(l==r) return l;
	int mid=(l+r)>>1;
	if(query(l,mid)) return find0(l,mid);
	return find0(mid+1,r);
}int find1(int p0,int l,int r){
	if(l==r) return l;
	int mid=(l+r)>>1;
	if(p0<l) return query(p0,mid)>1?find1(p0,l,mid):find1(p0,mid+1,r);
	return query(mid+1,p0)>1?find1(p0,mid+1,r):find1(p0,l,mid);
}int find(int p,int l,int r,int v){
	if(l==r) return l;
	int mid=(l+r)>>1;
	if(p<l) return query(p,mid)>v?find(p,l,mid,v):find(p,mid+1,r,v);
	return query(mid+1,p)>v?find(p,mid+1,r,v):find(p,l,mid,v);
}
void init(int c,int t){op=c;}
std::vector<int> perm(int n){
	memset(ans,-1,sizeof(ans));memset(ask,-1,sizeof(ask));
	int x=find0(0,n-1),y=query(x,n-1)>1?find1(x,x+1,n-1):find1(x,0,x-1);
	ans[x]=0,ans[y]=1;if(x>y) swap(x,y);int r=query(x,y);
	for(int i=2;i<n;i++){
		int nxt;
		if(r>i){for(int j=x+1;j<y;j++)if(ans[j]==-1){ans[j]=i;break;}}
		else{
			if(query(x,n-1)>i) nxt=find(x,y+1,n-1,i);
			else nxt=find(y,0,x-1,i);
			ans[nxt]=i;
			if(nxt<x) r=query(nxt,y),x=nxt;
			if(nxt>y) r=query(x,nxt),y=nxt;
		}
	}vector<int> f;
	for(int i=0;i<n;i++) f.push_back(ans[i]);
	return f;
}
