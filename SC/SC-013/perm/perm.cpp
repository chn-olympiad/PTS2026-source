//perm 2 2 1024
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

const int N=1e6+5;
int nn,l,r,lb,rb,mb,ls[N],rs[N];

void init(int c,int t){
	return;
}

inline int get(int l,int r){
	if(ls[l]==-1) ls[l]=query(l,nn-1);
	if(rs[r]==-1) rs[r]=query(0,r);
	return min(ls[l],rs[r]);
}

std::vector<int> perm(int n){
	nn=n;
	vector<int> ans(n);
	set<int> s;
	for(int i=0;i<n;++i) ans[i]=-1;
	for(int i=0;i<n;++i) s.insert(i);
	for(int i=0;i<n;++i) ls[i]=rs[i]=-1;
	ls[0]=rs[n-1]=n;
	l=r=0;
	for(int i=n-2;i>=0;--i){
		if(!get(0,i)){
			l=r=i+1;
			break;
		}
	}
	ans[l]=0;
	s.erase(l);
	for(int i=1;i<n;++i){
		if(get(l,r)>i){
			int now=*s.lower_bound(l);
			ans[now]=i;
			s.erase(now);
		}else if(get(0,r)>i){
			lb=0,rb=l-1;
			while(lb<rb){
				mb=(lb+rb+1)>>1;
				if(get(mb,r)>i) lb=mb;
				else rb=mb-1;
			}
			ans[lb]=i;
			l=lb;
			s.erase(lb);
		}else if(get(l,n-1)>i){
			lb=r+1,rb=n-1;
			while(lb<rb){
				mb=(lb+rb)>>1;
				if(get(l,mb)>i) rb=mb;	
				else lb=mb+1;
			}
			ans[lb]=i;
			r=lb;
			s.erase(lb);
		}else assert(0);
	}
	return ans;
}