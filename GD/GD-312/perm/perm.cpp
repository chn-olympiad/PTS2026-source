#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

struct tree{
	int l,r;
	int minn,lazy;
}t[120010];
int q[30010];

void up(int sum){
	t[sum].minn=min(t[sum*2].minn,t[sum*2+1].minn);
}
void build(int sum,int l,int r){
	t[sum].l=l,t[sum].r=r;
	t[sum].minn=1e9+7;
	if(l==r){
		t[sum].minn=q[l];
		return;
	}int mid=(l+r)/2;
	build(sum*2,l,mid);
	build(sum*2+1,mid+1,r);
	up(sum);
}
void modify(int sum,int l,int x){
	if(t[sum].l>l||t[sum].r<l) return;
	if(t[sum].l==l&&t[sum].r==l){
		t[sum].minn=x;
		return;
	}
	modify(sum*2,l,x);
	modify(sum*2+1,l,x);
	up(sum);
}

int ask(int sum,int l,int r){
	if(t[sum].l>r||t[sum].r<l) return 1e9+7;
	if(t[sum].l>=l&&t[sum].r<=r) return t[sum].minn;
	return min(ask(sum*2,l,r),ask(sum*2+1,l,r));
}

struct node{
	int l,r,id;
	operator <(const node o)const{
		if(r==o.r)return l<o.l; 
		return r<o.r;
	}
};

void init(int c,int t){
	return;
}

std::vector<int> perm(int n){
	node p[n+10];
	vector<int> ans(n,-0x3f);
	int l = 0,r = n-1,sum = -1,cnt=0;
	while(l<=r){
		int mid=(l+r)/2;
		if(query(0,mid)) sum=mid,r=mid-1;
		else l=mid+1;
	}
	l=r=sum;
	for(int i = 0;i < n;i++) q[i]=i;
	ans[sum]=0;
	q[sum]=1e9;
	for(int i = 1;i < n;i++){
		if(query(l,r)>i)p[++cnt]={l+1,r-1,i};
		else if(query(0,r)>i){
			int l1=0,r1=l-1,sum=-1;
			while(l1<=r1){
				int mid=(l1+r1)/2;
				if(query(mid,r)>i) sum=mid,l1=mid+1;
				else r1=mid-1;
			}
			l=sum;
			ans[sum]=i;
			q[sum]=1e9;
		}else{
			int l1=r+1,r1=n-1,sum=-1;
			while(l1<=r1){
				int mid=(l1+r1)/2;
				if(query(l,mid)>i) sum=mid,r1=mid-1;
				else l1=mid+1;
			}
			r=sum;
			ans[sum]=i;
			q[sum]=1e9;
		} 
	}
	sort(p+1,p+cnt+1);
	int k=0;
	build(1,0,n-1);
	for(int i = 1;i <= cnt;i++){
		k=ask(1,p[i].l,p[i].r);
		q[k]=1e9;
		ans[k]=p[i].id;
		modify(1,k,1e9);
	}
	return ans;
}
