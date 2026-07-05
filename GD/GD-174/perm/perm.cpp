#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4+10;
int a[N],now,nl,nr;

void init(int c,int t){
	for(int i=0;i<N;i++) a[i] = -1;
	now = 0;
}
void fill(int l,int r,int to){
	for(int i=l;i<=r;i++){
		if(now==to) break;
		if(a[i]==-1){
			a[i] = now;
			now++;
		}
	}
}
vector<int> perm(int n){
	for(int i=0;i<N;i++) a[i] = -1;
	now = 0;
	//找 0 二分 
	int l,r,mid;
	l = 0,r = n-1;
	mid = (l+r)/2;
	while(l<r){
		int q = query(mid+1,r);
		if(q!=now) l = mid+1;
		else r = mid;
		mid = (l+r)/2;
	}
	a[l] = 0;
	nl = nr = l;
	now++;
	while(now<n){
		//利用当前信息找下一个数 二分 
		bool b = false; //找到了 
		int pos = -1;
		//左侧 
		if(nl!=0 && !b){
			l = 0,r = nl-1;
			mid = (l+r)/2;
			while(l<r){
				int q = query(mid+1,nr);
				if(q!=now) l = mid+1;
				else r = mid;
				mid = (l+r)/2;
			}
			//l==r
			int q = query(l,nr);
			if(q!=now){
				pos = l;
				b = true;
			} 
		}
		//右侧 
		if(nr!=n-1 && !b){
			l = nr+1,r = n-1;
			mid = (l+r)/2;
			while(l<r){
				int q = query(nl,mid);
				if(q!=now) r = mid;
				else l = mid+1;
				mid = (l+r)/2;
			}
			int q = query(nl,r);
			if(q!=now){
				pos = r;
				b = true;
			}
		}
		if(!b){
			//两侧都没找到那就是在区间内
			fill(nl,nr,now+1);
		}
		else{
			//更新已知区间
			a[pos] = now++;
			if(pos<nl) nl = pos;
			else nr = pos;
			if(nr-1>=nl+1){
				int q = query(nl,nr);
				fill(nl+1,nr-1,q);
			} 
		}
	}
	vector<int> ans;
	for(int i=0;i<n;i++) ans.push_back(a[i]);
	return ans;
}
