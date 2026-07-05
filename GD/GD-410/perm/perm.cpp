#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
static const int N=3e4+5;
static set<int>S;
static unordered_map<int,int>w[N];
static int Tid,n;
void init(int c,int t){Tid=c;}
int prod(int l,int r){
	if(w[l].count(r))return w[l][r];
	return w[l][r]=query(l,r);
}int findl(int r,int p,int v){
	int l=0,ans=0;
	while(l<=r){
		int m=(l+r+1)/2;
		if(prod(m,p)>v)ans=m,l=m+1;
		else r=m-1;
	}return ans;
}int findr(int l,int p,int v){
	int ans=0,r=n-1;
	while(l<=r){
		int m=(l+r+1)/2;
		if(prod(p,m)>v)ans=m,r=m-1;
		else l=m+1;
	}return ans;
}vector<int>perm(int _n){
	n=_n;
	vector<int>p(n),vis(n);
	for(int i=0;i<n;++i)w[i].clear(),S.insert(i);
	w[0][n-1]=n;
	int l=0,r=0;
	if(Tid<9||Tid>10)l=r=findr(0,0,0),w[0][0]=1;
	S.erase(l),vis[0]=1;
	if(Tid>=13&&Tid<=14){
		for(int i=1;i<n;++i){
			if(w[0].count(r)){
				if(w[0][r]>i){
					p[--l]=i;
				}else p[++r]=i;
			}else if(w[l].count(n-1)){
				if(w[l][n-1]>i)p[++r]=i;
				else p[--l]=i;
			}else if(prod(0,r)>i)p[--l]=i;
			else p[++r]=i;
		}return p;
	}for(int i=1;i<n;++i){
		if(vis[i])continue;
		int w=prod(0,r)>i?findl(l-1,r,i):findr(r+1,l,i);
		p[w]=i,vis[i]=1,S.erase(w);
		if(w<l)l=w;
		else r=w;
		int u=prod(l,r);
		for(int j=i+1;j<u;++j){
			auto it=S.lower_bound(l);
			vis[j]=1,p[*it]=j,S.erase(it);
		}
	}return p;
}