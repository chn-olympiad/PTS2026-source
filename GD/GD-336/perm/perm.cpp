#include "bits/stdc++.h"
#include "perm.h"
int p[30005],answer[30005],b[120005];
void init(int c,int t){
    return;
}
void add(int x,int l,int r,int t,int y){
	if(l==r) return void(b[x]+=y);
	int mid=(l+r)>>1;
	if(mid>=t) add(x*2,l,mid,t,y);
	else add(x*2+1,mid+1,r,t,y);
	b[x]=b[x*2]+b[x*2+1];
}
int sum(int x,int l,int r,int s,int e){
	if(s<=l && r<=e) return b[x];
	if(l>e || r<s) return 0;
	int mid=(l+r)>>1;
	return sum(x*2,l,mid,s,e)+sum(x*2+1,mid+1,r,s,e);
}
void solve(int n,int i,int j,int now){
	if(now>=n) return;
	//处理中间情况 
	if(i!=j && query(i,j)>now){
		int l=i,r=j;
		while(l<r){
			int mid=(l+r)>>1;
			if(sum(1,1,n,i+1,mid+1)!=mid-i+1) r=mid;
			else l=mid+1;
		}
		answer[l]=now,add(1,1,n,l+1,1);
		solve(n,i,j,now+1);
		return;
	}
	//处理右边情况
	if(j!=n-1 && query(i,n-1)>now){
		int l=j+1,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(i,mid)>now) r=mid;
			else l=mid+1;
		}
		answer[l]=now,add(1,1,n,l+1,1);
		solve(n,i,l,now+1);
		return;
	} 
	//处理左边情况
	if(i && query(0,j)>now){
		int l=0,r=i-1,pos=0;
		while(l<=r){
			int mid=(l+r)>>1;
			if(query(mid,j)>now) pos=mid,l=mid+1;
			else r=mid-1;
		}
		answer[pos]=now,add(1,1,n,pos+1,1);
		solve(n,pos,j,now+1);
		return;
	} 
}
std::vector<int> perm(int n){
	std::memset(b,0,sizeof b);
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		if(query(0,mid)) r=mid;
		else l=mid+1;
	}
	answer[l]=0,add(1,1,n,l+1,1),solve(n,l,l,1);
    std::vector<int> answer_perm;
    for(int i=0;i<n;i++) answer_perm.push_back(answer[i]);
    return answer_perm;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
perm.exe
*/
