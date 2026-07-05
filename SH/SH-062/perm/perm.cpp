#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
map<pair<int,int>,int>q;
int qry(int l,int r){
	if(q.count({l,r}))return q[{l,r}];
	return q[{l,r}]=query(l,r);
}
struct Q{
	int r,x;
	bool operator<(const Q&b)const{
		return r>b.r;
	}
};
vector<int>perm(int n) {
	q.clear();
	vector<int>a(n);
	vector<vector<Q>>ql(n);
	int l=0,r=n-1;
	int nl=0,nr=n-1;
	while(nl<nr){
		int mid=(nl+nr)>>1;
		if(qry(l,mid))nr=mid;
		else nl=mid+1;
	}
	l=r=nl;a[nl]=-1;
	for(int i=1;i<n;i++){
		if(qry(l,r)>i){
			ql[l].push_back({r,i});
		}else if(qry(0,r)>i){
			nl=0,nr=r;
			while(nl<nr){
				int mid=(nl+nr+1)>>1;
				if(qry(mid,r)>i)nl=mid;
				else nr=mid-1;
			}
			l=nl;
			if(!a[nl])a[nl]=i;
			else ql[nl].push_back({r,i});
		}else{
			nl=l,nr=n-1;
			while(nl<nr){
				int mid=(nl+nr)>>1;
				if(qry(l,mid)>i)nr=mid;
				else nl=mid+1;
			}
			r=nl;
			if(!a[nl])a[nl]=i;
			else ql[l].push_back({nl,i});
		}
	}
	priority_queue<Q>q;
	for(int i=0;i<n;i++){
		for(auto&i:ql[i])
			q.push(i);
		if(!a[i])a[i]=q.top().x,q.pop();
	}
	for(auto i:a)if(a[i]<0)++a[i];
    return a;
}
