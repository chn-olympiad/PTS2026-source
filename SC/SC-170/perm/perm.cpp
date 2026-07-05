#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c,t,n;
void init(int C,int T){c=C,t=T;}
const int N=3e4+9;
int nxt[N];
vector<int>a;
int find(int x){return nxt[x]==x?x:nxt[x]=find(nxt[x]);}
void insert(int x,int y){int u=find(x);a[u]=y;nxt[u]=nxt[u+1];}
map<pair<int,int>,int>vis;
int my_query(int l,int r){
	if(!vis.count({l,r}))
		vis[{l,r}]=query(l,r);
	return vis[{l,r}];
}
void dfs(int l,int r,int mex){
	if(mex==n)return;
	if((((c==11||c==12)&&l)?my_query(l-1,r):my_query(0,r))>mex){
		int L=0,R=l,M;
		if(c==11||c==12)L=l;
		while(L<R){
			M=(L+R)>>1;
			if(my_query(M,r)>mex)L=M+1;
			else R=M;
		}
		int new_mex=my_query(L-1,r);
		for(int i=mex;i<new_mex;i++)insert(L-1,i);
		dfs(L-1,r,new_mex);
	}else{
		int L=r+1,R=n-1,M;
		if(c==11||c==12)R=r+1;
		while(L<R){
			M=(L+R)>>1;
			if(my_query(l,M)>mex)R=M;
			else L=M+1;
		}
		int new_mex=my_query(l,L);
		insert(L,mex);
		for(int i=mex+1;i<new_mex;i++)insert(l,i);
		dfs(l,L,new_mex);
	}
}
vector<int>perm(int N){
	n=N;a.resize(n);
	for(int i=0;i<n;i++)nxt[i]=i,a[i]=0;
	vis.clear();
	int l=0,r=n-1,mid;
	if(c==9||c==10)r=0;
	while(l<r){
		mid=(l+r)>>1;
		if(my_query(0,mid)>0)r=mid;
		else l=mid+1;
	}
	insert(l,0);
	dfs(l,l,1);
	return a;
}