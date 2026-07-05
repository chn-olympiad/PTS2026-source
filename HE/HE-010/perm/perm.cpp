#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int n,F;
map<pair<int,int>,int> mp; 
void init(int c, int t){
	if(c==9 || c==10) F=1;
	else if(c==11 || c==12) F=2;
}
int Query(int l,int r){
	if(mp[make_pair(l,r)]) return mp[make_pair(l,r)]-1;
	mp[make_pair(l,r)]=query(l,r)+1;
	return mp[make_pair(l,r)]-1;
}
int solve(int x,int l,int r){
	if(l==-1){
		if(F==1) return 0;
		int fl=0,fr=n-1;
		while(fl<=fr){
			int mid=(fl+fr)>>1;
			if(Query(0,mid)<=x) fl=mid+1;
			else fr=mid-1;
		}
		return fl;
	}
	if(F==2){
		if(r<n-1 && Query(l,r+1)>x) return r+1;
		return l-1;
	}
	if(!l || (r<n-1 && Query(0,r)<=x)){
		int p=r+1;
		while(p<n-1 && Query(l,p)<=x) p++;
		return p; 
	}
	int p=l-1;
	while(p>0 && Query(p,r)<=x) p--;
	return p;
}
vector<int> perm(int N){
	n=N; mp.clear();
	int l,r;
	vector<int> ans;
	set<int> s;
	for(int i=0;i<n;i++) ans.push_back(-1),s.insert(i);
	l=r=solve(0,-1,-1); s.erase(l);
	ans[l]=0; mp[make_pair(l,l)]=1;
	for(int i=1;i<n;i++){
		int p=solve(i,l,r);
		ans[p]=i; s.erase(p);
		l=min(l,p); r=max(r,p);
		if(F==2) continue;
		int w=Query(l,r); p=l;
		while(w>i+1){
			int p=(*s.lower_bound(l));
			s.erase(p);
			ans[p]=(++i);
		}
	}
	return ans;
}
