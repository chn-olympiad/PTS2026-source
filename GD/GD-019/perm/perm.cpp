#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int ID;
int p[N];
void init(int c, int t) {
	ID=c;
    return;
}
map<pair<int,int>,int> mp;
int Q(int l,int r){
	if(mp.count({l,r}))return mp[{l,r}];
	return mp[{l,r}]=query(l,r);
}
int l,r,x;
queue<int> q;
void I(int i){
	int tmp=x;
	x=Q(l,r);
//	cerr<<i<<" "<<x<<" "<<tmp<<" "<<q.size()<<endl;
	if(x!=tmp){
		p[i]=tmp;
		for(int i=tmp+1;i<x;i++)p[q.front()]=i,q.pop();
	}else q.push(i);
}
void work(int n){
	int p0=0;
	if(9<=ID&&ID<=10)p0=0;
	else {int l=0,r=n-1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(Q(0,mid)>0)p0=mid,r=mid-1;
			else l=mid+1;
		}
	}
	l=p0,r=p0,x=1,p[p0]=0;
	if(ID>=13&&ID<=14){
		while(l>0||r<n-1){
	//		cerr<<l<<" "<<r<<" "<<x<<endl; 
			if(l==0)p[++r]=x++;
			else if(r==n-1)p[--l]=x++;
			else {
				if(Q(l-1,r)==x)p[++r]=x++;
				else p[--l]=x++;
			}
		}
		return ; 
	}
	while(l>0||r<n-1){
//		cerr<<l<<" "<<r<<" "<<x<<endl; 
		if(l==0)I(++r);
		else if(r==n-1)I(--l);
		else {
			int tmp=x;
			if(Q(0,r)==x){
				while(tmp==x)I(++r); 
			}else {
				while(tmp==x)I(--l);			
			}
		}
	}
}
std::vector<int> perm(int n) {
	mp.clear(),work(n);
	while(!q.empty())q.pop();
	vector<int> g;
	for(int i=0;i<n;i++)g.push_back(p[i]);
//	for(int i=0;i<n;i++)cerr<<p[i]<<" ";
//	puts("");
    return g;
} 


