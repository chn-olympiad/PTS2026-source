#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;

int C;
void init(int c,int t){
	C=c;
}
map<int,int> mp,lst;
map<int,vector<int>> zy;
map<int,pair<int,int>> eg;
map<pair<int,int>,int> pm;
map<int,int> inq;
const int N=505;
int G[N][N];
vector<int> cs;
queue<int> q;
void dfs(int x,int l,int kk,int nn,int lt){
	if(x==kk+1){
		for(int i:cs) for(int j:cs) G[i][j]^=1;
		int du=0;
		for(int i=1;i<=nn;i++) for(int j=i+1;j<=nn;j++){
			if(G[i][j]) du|=1<<pm[{i,j}];
		}
		if(mp.find(du)==mp.end()||mp[du]>mp[l]+1){
			mp[du]=mp[l]+1,lst[du]=l;
			zy[du]=cs;
			if(!inq[du]) q.push(du);
		}
		for(int i:cs) for(int j:cs) G[i][j]^=1;
		return;
	}
	for(int i=lt+1;i<=nn;i++){
		cs.push_back(i);
		dfs(x+1,l,kk,nn,i);
		cs.pop_back();
	}
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	if(C==1||C==2){
		mp.clear(),lst.clear(),pm.clear(),inq.clear();
		int bs=0,tot=0;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++){
			eg[tot+1]={i,j};
			pm[{i,j}]=++tot;
		}
		for(int i=0;i<m;i++) bs|=(1<<pm[{u[i],v[i]}]);
		mp[bs]=0;
		q.push(bs);
		while(!q.empty()){
			int f=q.front(),l=f;q.pop();inq[f]=0;
			for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) G[i][j]=0;
			while(f){
				int lg=__lg(f&-f);
				G[eg[lg].first][eg[lg].second]=G[eg[lg].second][eg[lg].first]=1;
				f-=f&-f;
			}
			dfs(1,l,k,n,0);
		}
		int mx=0,id=0;
		for(pair<int,int> i:mp){
			int pp=0;
			int j=i.first;
			while(j){
				pp++;
				j-=j&-j;
			}
			if(pp>mx) id=i.first,mx=pp;
		}
		report(mx);
		vector<vector<int>> v;
		while(id!=bs){
			v.push_back(zy[id]);
			id=lst[id];
		}
		reverse(v.begin(),v.end());
		for(auto i:v) invert(i);
		return;
	}
}