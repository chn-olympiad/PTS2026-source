#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int maxn=1e5+15;
int a[maxn];
void init(int c,int t){
	return;
}
unordered_map<int,int> mp[maxn];
int que(int l,int r){
	if(!mp[l].count(r)){
		mp[l][r]=query(l,r);
	}
	return mp[l][r];
}
std::vector<int> perm(int n){
	for(int i=0;i<n;i++) a[i]=-1,mp[i].clear();
	set<int> s;
	for(int i=0;i<n;i++) s.insert(i);
	int L=0,R=n-1,pos=0;
	while(L<=R){
		int mid=(L+R)>>1;
		if(que(0,mid)) pos=mid,R=mid-1;
		else L=mid+1;
	}
	a[pos]=0;
	int l=pos,r=pos;
	s.erase(pos);
	for(int i=1;i<n;i++){
		if(que(l,r)!=i){
			int x=*s.upper_bound(l);
			a[x]=i;
			s.erase(x);
			continue;
		}
		if(que(0,r)!=i){
			while(l>0){
				--l;
				if(que(l,r)!=i) break;
			}
			a[l]=i;
			s.erase(l);
		}
		else{
			while(r<n-1){
				++r;
				if(que(l,r)!=i) break;
			}
			a[r]=i;
			s.erase(r);
		}
	}
	vector<int> res;
	for(int i=0;i<n;i++) res.push_back(a[i]);
	return res;
}
