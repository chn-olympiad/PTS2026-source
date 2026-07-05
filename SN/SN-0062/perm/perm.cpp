#include<bits/stdc++.h>

#include "perm.h"

using namespace std;

void init(int c, int t);

vector<int> perm(int n);

int C, T;

void init(int c, int t){
	C = c, T = t;
}

map<pair<int,int>,int> Q;

int kl, kr;
int last=1;

int get(int l, int r) {
	if(Q.count({l,r}))return Q[{l,r}];
	else return Q[{l,r}]=query(l-1,r-1);
}

vector<int> perm(int n) {
	Q.clear();
	kl=kr=0;
	last=1;
	vector<int> ans(n,-1);
	queue<int> q;
	int l = 1, r = n, p0;
	while (l <= r) {
		int mid = (l+r)>>1;
		int x = Q[{l,mid}]=query(l-1,mid-1);
		if(x==0){
			l=mid+1;
		}else{
			p0=mid,r=mid-1;
		}
	}
	
	kl = kr = p0, ans[p0-1]=0;
	
	for(int i = 1; i < n; i=last) {
		if(get(1, kr)>i) {
			l=1,r=kl-1;
			int pi=1;
			while(l<=r){
				int mid=(l+r)>>1;
				int x=get(mid,kr);
				if(x>i){
					pi=mid,l=mid+1;
				}else{
					r=mid-1;
				}
			}
			ans[pi-1]=i;
			for(int i=pi+1;i<kl;++i)q.push(i);
			kl = pi;
		} else if(get(kl,n)>i){
			l=kr+1,r=n;
			int pi=n;
			while(l<=r){
				int mid=(l+r)>>1;
				int x=get(kl,mid);
				if(x>i){
					pi=mid,r=mid-1;
				}else{
					l=mid+1;
				}
			}
			ans[pi-1]=i;
			for(int i=kr+1;i<pi;++i)q.push(i);
			kr = pi;
		}
		last=get(kl,kr);
		for(int j=i+1;j<last;++j){
			ans[q.front()-1]=j;
			q.pop();
		}
	}
		
	return ans;
}
