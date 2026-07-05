#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=3e4+20;
vector<int> ans;
struct segment_tree{
	int tree[maxn<<2];
	#define ls(p) p<<1
	#define rs(p) p<<1|1
	#define push_up(p) tree[p]=min(tree[ls(p)],tree[rs(p)])
	void build(int p,int l,int r){
		tree[p]=-1;
		if(l==r) return;
		int mid=l+r>>1;
		build(ls(p),l,mid),build(rs(p),mid+1,r);
	}
	int update(int p,int l,int r,int x,int y,int k){
		if(x<=l&&r<=y&&tree[p]!=-1) return 0; 
		if(l==r) return tree[p]=k,1;
		int mid=l+r>>1,res=0;
		if(x<=mid) res|=update(ls(p),l,mid,x,y,k);
		if(y>mid&&!res) res|=update(rs(p),mid+1,r,x,y,k);
		push_up(p);return res;
	}
	void ask(int p,int l,int r){
		if(l==r) return ans.push_back(tree[p]),void();
		int mid=l+r>>1;
		ask(ls(p),l,mid),ask(rs(p),mid+1,r);
	}
}S;
int pos,L[maxn],R[maxn];
inline int getr(int n,int x,int k){
	int l=x+1,r=n-1,res=0;
	while(l<=r){
		int mid=l+r>>1;
		if(L[mid]>k) res=mid,r=mid-1;
		else l=mid+1;
	}
	return res;
} 
inline int getl(int n,int x,int k){
	int l=0,r=x-1,res=0;
	while(l<=r){
		int mid=l+r>>1;
		if(R[mid]>k) res=mid,l=mid+1;
		else r=mid-1;
	}
	return res;
}
vector<int> perm(int n){//记得换
	S.build(1,0,n-1),L[n-1]=n,pos=0;
	for(int i=n-2;i>=0;i--){
		L[i]=query(0,i);
		if(L[i]==0){pos=i+1;break;}
	}
	R[0]=n;
	for(int i=1;i<=pos;i++) R[i]=query(i,n-1);
	int x=S.update(1,0,n-1,pos,pos,0);
	int l=pos,r=pos,fw;
	for(int now=1;now<=n-1;now++){
		if(L[r]==now) r=getr(n,r,now),fw=S.update(1,0,n-1,r,r,now);
		else if(R[l]==now) l=getl(n,l,now),fw=S.update(1,0,n-1,l,l,now);
		else S.update(1,0,n-1,l,r,now);
	}
	ans.clear(),S.ask(1,0,n-1);
	return ans;
}
void init(int c,int t){}