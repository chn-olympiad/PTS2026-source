#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

const int S=1<<20;
int cnt[S],now,num,mx;
void init(int c,int t){
	for(int i=1;i<S;++i) cnt[i]=cnt[i>>1]+(i&1);
	return;
}
bool vis[505][505];
vector<int>tmp,ans,tp;
inline bool work(int s,int n){
	tp.clear();
	for(int j=0;j<n;++j) if((s>>j)&1) tp.push_back(j+1);
	int res=0;
	for(int i=0;i<int(tp.size());++i){
		for(int j=i+1;j<int(tp.size());++j){
			if(vis[tp[i]][tp[j]]) --res;
			else ++res;
		}
	}
	if(res>0){
		num+=res;
		for(int i=0;i<int(tp.size());++i){
			for(int j=i+1;j<int(tp.size());++j){
				vis[tp[i]][tp[j]]^=1;
				vis[tp[j]][tp[i]]^=1;
			}
		}
		ans.push_back(s);
		return true;
	}
	return false;
} 
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	srand(time(0));
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j) vis[i][j]=false;
	num=m,mx=1<<n;now=0;
	for(int i=0;i<m;++i) vis[u[i]][v[i]]=vis[v[i]][u[i]]=true;
	bool op=true;tmp.clear();ans.clear();
	for(int i=0;i<mx;++i) if(cnt[i]==k) tmp.push_back(i);
	for(int x,y,i=0;i<int(tmp.size());++i){
		x=rand()%(int(tmp.size()));
		y=rand()%(int(tmp.size()));
		swap(tmp[x],tmp[y]);
	}
	while(op){
		op=false;
		for(int i:tmp){
			op|=work(i,n);
			if(now==p) break;
		}
	}
	report(num);
	while(int(ans.size())>p) ans.pop_back();
	for(int i:ans){
		tp.clear();
		for(int j=0;j<n;++j) if((i>>j)&1) tp.push_back(j+1);
		invert(tp);
	}
	return;
} 
/*
0 1
4 2 2 20
1 2
2 3

0 1
6 1 3 20
1 2

*/
