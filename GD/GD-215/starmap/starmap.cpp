#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
typedef unsigned long long ull;
bitset<512>g[512];
unordered_set<ull>vis,vis2;
int ans,n,k,p;
vector<vector<int> >ops;
void dfs1(int);
ull hh(){
	ull x=0;
	for(ull i=1,p=1;i<=n;p<<=1,++i){
		for(ull j=i+1,q=1;j<=n;q<<=1,++j){
			x+=(int)g[i][j]*(p+q)^p^q;
		}
	}
	return x;
}
ull hh2(const vector<int>&v){
	ull x=0;
	for(ull i=0,p=1;i<v.size();++i,p<<=1)
	x+=v[i]*p;
	return x;
}
void idfs1(int l,int s,vector<int>&c,int t){
	if(l==k){
		if(vis2.find(hh2(c))!=vis2.end())return;
		bitset<512>tmp;
		for(int i=0;i<c.size();++i)tmp[c[i]]=1;
		for(int i=0;i<c.size();++i)g[c[i]]^=tmp;
		int s2=0;
		for(int i=1;i<=n;++i)
			for(int j=i+1;j<=n;++j)
				s2+=g[i][j];
		if(s2>s){
			int oa=ans;
			vis2.insert(hh2(c));
			dfs1(t+1);
			vis2.erase(hh2(c));
			if(ans!=oa)
				ops.push_back(c);
		}
		for(int i=0;i<c.size();++i)g[c[i]]^=tmp;
	}
	if(l==0){
		c.push_back(1); 
		for(;c[0]<=n;++c[0])idfs1(l+1,s,c,t);
		c.pop_back();
	}else{
		c.push_back(c.back()+1);
		for(;c[l]<=n;++c[l])idfs1(l+1,s,c,t);
		c.pop_back();
	}	
}
void dfs1(int t){
	if(vis.find(hh())==vis.end())vis.insert(hh());
	else return;
	int s=0;
	for(int i=1;i<=n;++i)
		for(int j=i+1;j<=n;++j)
			s+=g[i][j];
	if(s>ans){
		ans=s;
		ops.clear();
	}
	if(t>p||t>n*(n-1)/2)return;
	vector<int>c;
	idfs1(0,s,c,t);
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	for(int i=0;i<=n;++i)
	for(int j=0;j<=n;++j)
	g[i][j]=0;
	vis.clear();
	ops.clear();
	for(int i=0;i<m;++i)g[u[i]][v[i]]=1;
	ans=0;
	::n=n,::k=k,::p=p;
	dfs1(0);
	report(ans);
	for(auto&i:ops)invert(i);
	for(auto&i:ops){
		for(auto&j:i)cerr<<j<<' ';
		cerr<<endl;
	}
}
