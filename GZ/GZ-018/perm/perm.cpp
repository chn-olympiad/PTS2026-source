//GZ-018 遵义市第四中学 刘林志远 

#include "perm.h"
#include <cmath>
#include <queue>
#include <vector>
#include <cstdio>

constexpr int maxn=3e4+100;

int ans[maxn];
bool cfm[maxn];

struct node{
	int l,r,x;
};

std::queue<node> q;

int C,T;

void init(int c,int t) {
	C=c,T=t;
	return;	
}

std::pair<int,int> bs(int l,int r,int x,int n) {
	int len=0,k;
	int lk=0,rk=15,L,R;
	while(lk<rk) {
		int md=lk+rk>>1;
		L=std::max(0,l-(1<<md));
		R=std::min(n-1,r+(1<<md));
		if(query(L,R)>x) rk=md;
		else lk=md+1;
	}
	k=lk;
	for(int i = k; ~i; i--) {
		int d=(1<<i)-1;
		L=std::max(0,l-len-d);
		R=std::min(n-1,r+len+d);
		if(query(L,R)<=x) len+=1<<i;
	}
	L=std::max(0,l-len);
	R=std::min(n-1,r+len);
	int a=query(L,r);
	int b=query(l,R);
	return a>b?std::make_pair(L,a):std::make_pair(R,b);
}

std::pair<int,int> fd(int l,int r,int x,int n) {
	if(l+n-r>14) return bs(l,r,x,n);
	for(int i = l; ~i; i--) {
		int a=query(i,r);
		if(a>x) return {i,a};
	}
	for(int i = r+1; i < n; i++) {
		int a=query(l,i);
		if(a>x) return {i,a};
	}
} 

std::vector<int> perm(int n) {
	for(int i = 0; i < n; i++) ans[i]=cfm[i]=0;
	while(!q.empty()) q.pop();
	int l,r,z;
	l=r=fd(0,0,0,n).first;
	ans[l]=0;
	z=l;
	cfm[0]=1;
	for(int i = 1; i < n; i++) {
		auto res=fd(l,r,i,n);
		int pos=res.first,x=res.second;
		ans[pos]=i;
		cfm[i]=1;
		if(pos<l) l=pos;
		else r=pos;
		q.push({l,r,x}); 
		i=x-1;
	}
	q.push({0,n-1,n-1});
	int nc=1;
	while(!q.empty()) {
		auto now=q.front();
		q.pop();
		int L=now.l,R=now.r,x=now.x;
		for(int i = L; i <= R; i++) {
			if(ans[i]||i==z) continue;
			while(cfm[nc]) nc++;
			ans[i]=nc;
			nc++;
			if(nc>=x) break;
		}
	}
	std::vector<int> res;
	for(int i = 0; i < n; i++) {
		res.push_back(ans[i]);
//		printf("%d ",ans[i]);
	}
//	printf("\n");
	return res;
}
