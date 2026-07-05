//GZ-038 张景奕 北京师范大学贵阳附属中学
#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
#define ar(x,y) ((x)*10+(y))

bitset <100> a;
int N,M,K,P;
vector <vector<int> > ans,stk;
int maxi=0;
void dfs(int x);
void make(int x,int fl,int l);

void dfs(int x)
{
	if(a.count()>maxi) {
		maxi=a.count();
		ans=stk;
	}
	if(x==P) return ;
	vector <int> nl(K,0);
	stk.push_back(nl);
	make(x,K,1);
	stk.pop_back();
}

void make(int x,int fl,int l)
{
	if(fl==0) {
		dfs(x+1);
		return ;
	}
	for(int i=l;i<=N-fl+1;i++) {
		stk[stk.size()-1][fl]=i;
		for(int j=K;j>fl;j--) a[ar(i,j)]=!a[ar(i,j)];
		make(x,fl-1,i+1);
		for(int j=K;j>fl;j--) a[ar(i,j)]=!a[ar(i,j)];
	}
}


void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u,
    vector<int> v) {
	N=n,M=m,K=k,P=min(p,n*(n-1)/2);
	a.reset();
	for(int i=0;i<m;i++) {
		a[ar(min(u[i],v[i]),max(u[i],v[i]))]=1;
	}
	maxi=a.count();
	ans={};
	dfs(1);
	report(maxi);
	for(auto i:ans) {
		invert(i);
	}
//    invert(std::vector<int>{1, 3});
//    invert(std::vector<int>{1, 4});
//    invert(std::vector<int>{2, 4});
//    invert(std::vector<int>{3, 4});
}
