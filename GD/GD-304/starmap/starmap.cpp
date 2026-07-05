#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
void init(int c,int t){
	return;
}
int gt(int x,int y,int n){
	if(x>y)swap(x,y);
	return (x-1)*(n+n-x)/2+y-x-1;
}
set<int>s;
vector<int>a;
void dfs(int x,int k,int n){
	if(a.size()>k||k-a.size()>x)return;
	if(!x){
		int t=0;
		for(int i:a)for(int j:a)if(i!=j)t|=1<<gt(i,j,n);
		s.insert(t);
		return;
	}
	dfs(x-1,k,n);
	a.push_back(x);
	dfs(x-1,k,n);
	a.pop_back();
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	map<int,int>mp,pre;
	queue<int>q;
	int t=0,mx=0,f;
	for(int i=0;i<m;i++)t|=1<<gt(u[i],v[i],n);
	s.clear();
	dfs(n,k,n);
	q.push(t);
	while(!q.empty()){
		int x=q.front(),l=mp[x],o=__builtin_popcount(x);
		q.pop();
		if(o>mx)mx=o,f=x;
		for(auto i:s){
			int y=x^i;
			if(mp.count(y))continue;
			mp[y]=l+1,pre[y]=i;
			q.push(y);
		}
	}
	report(mx);
	while(f!=t){
		int r=pre[f];
		vector<int>t;
		for(int i=1;i<=n;i++){
			bool f=0;
			for(int j=1;j<=n;j++){
				if(i==j)continue;
				if(r&1<<gt(i,j,n)){
					f=1;
					break;
				}
			}
			if(f)t.push_back(i);
		}
		invert(t);
		f^=r;
	}
}
