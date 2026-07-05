#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
typedef pair<int,int>pii;
int id[N],a[N],idx=0;
bool st[N];
priority_queue<pii,vector<pii>,greater<pii> >heap;
struct GG {
	int l,r,x;
	bool operator <(const GG &t)const {
		if(l!=t.l) return l<t.l;
		return r<t.r;
	}
} x[N];
void init(int c, int t) {
	return;
}
vector<int> perm(int n) {
	memset(id,0,sizeof id);
	memset(st,0,sizeof st);
	a[1]=query(1,n-1);
	while(heap.size()) heap.pop();
	id[a[1]]=1;
	idx=0;
	int minv=a[1];
	if(a[1]!=0) {
		for(int i=2; i<n; i++) {
			int x=query(i,n-1);
			if(x<minv) {
				minv=x;
				id[x]=i;
			}
			if(x==0) {
				break;
			}
		}
	}
	a[n]=query(0,n-2);
	minv=a[n];
	id[a[n]]=n;
	for(int i=n-1; i>id[0]; i--) {
		int x=query(0,i-2);
		if(x<minv) {
			minv=x;
			id[x]=i;
		}
	}
	for(int i=0,tl=id[0],tr=id[0]; i<n; i++) {
		if(id[i]) {
			a[id[i]]=i;
			st[id[i]]=1;
			tl=min(tl,id[i]);
			tr=max(tr,id[i]);
		} else {
			x[++idx]= {tl,tr,i};
		}
	}
	sort(x+1,x+1+idx);
	for(int i=1,j=0;i<=n;i++){
		while(j<idx&&x[j+1].l==i){
			j++;
			heap.push({x[j].r,x[j].x});
		}
		if(heap.size()&&!st[i]){
			auto t=heap.top();
			heap.pop();
			a[i]=t.second;
		}
	}
	vector<int>tmp;
	tmp.clear();
	for(int i=1; i<=n; i++) {
		tmp.push_back(a[i]);
	}
	return tmp;
}
//0 1
//6 
//4 2 3 5 0 1
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
