#include <bits/stdc++.h> 
#include "perm.h"
using namespace std;
const int N=3e4+5;
int tree[N<<2],type;
void init(int c,int t){
	type=c;
    return;
}
int query(int l,int r);
void build(int rt,int l,int r){
	tree[rt]=-1;
	if(l==r)return;
	int mid=(l+r)>>1;
	build(rt*2,l,mid),build(rt*2+1,mid+1,r);
}
void update(int rt,int l,int r,int x,int d){
	if(l==r){
		tree[rt]=d;
		return;
	}
	int mid=(l+r)>>1;
	if(x<=mid)update(rt*2,l,mid,x,d);
	else update(rt*2+1,mid+1,r,x,d);
	tree[rt]=min(tree[rt*2],tree[rt*2+1]);
}
int query(int rt,int l,int r,int x,int y){
	if(tree[rt]!=-1)return -1;
	if(l==r)return l;
	int mid=(l+r)>>1;
	if(x<=mid){
		int cnt=query(rt*2,l,mid,x,y);
		if(cnt!=-1)return cnt;
	}
	if(y>mid){
		int cnt=query(rt*2+1,mid+1,r,x,y);
		if(cnt!=-1)return cnt;
	}
	return -1;
}
vector<int>ans;
void print(int rt,int l,int r){
	if(l==r){
		ans.push_back(tree[rt]);
		return;
	}
	int mid=(l+r)>>1;
	print(rt*2,l,mid),print(rt*2+1,mid+1,r);
}
std::vector<int>perm(int n){
    int l=0,r=n-1,pos=0,i=1;
    if(type<9||type>10)while(l<=r){
    	int mid=(l+r)>>1;
    	if(query(0,mid))pos=mid,r=mid-1;
    	else l=mid+1;
	}
	build(1,0,n-1);
	l=pos,r=pos;
	update(1,0,n-1,pos,0);
	if(type>=11&&type<=12){
		for(int i=1;i<n;i++){
			if(l==0)r++,update(1,0,n-1,r,i);
			else if(r==n-1)l--,update(1,0,n-1,l,i);
			else{
				if(query(l,r+1)==i)l--,update(1,0,n-1,l,i);
				else r++,update(1,0,n-1,r,i);
			}
		}
	}else while(i<n){
		int flag=-1;
		if(r==n-1)flag=1;
		if(l==0)flag=0;
		if(flag==-1)flag=(query(0,r)>i?1:0);
		if(flag){
			int now;
			while(true){
				l--;
				now=query(l,r);
				if(now>i)break;
			}
			update(1,0,n-1,l,i),i++;
			while(i<now){
				update(1,0,n-1,query(1,0,n-1,l,r),i);
				i++;
			}
		}else{
			int now;
			while(true){
				r++;
				now=query(l,r);
				if(now>i)break;
			} 
			update(1,0,n-1,r,i),i++;
			while(i<now){
				update(1,0,n-1,query(1,0,n-1,l,r),i);
				i++;
			}
		}
	}
	ans.clear();
	print(1,0,n-1);
	return ans;
}
