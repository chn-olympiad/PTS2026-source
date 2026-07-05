#include<iostream>
#include<vector>
#include "starmap.h"
using namespace std;
constexpr int N=505;
int C,n,m,k,p; bool mp[N][N];
vector<int> ans[N];
vector<int> sta;


void dfs(int x,int dep,int &maxn){
	if(dep==k){
		int cnt=0;
		for(int i=0;i<k;i++)
			for(int j=i+1;j<k;j++)
				if(mp[sta[i]][sta[j]])cnt--;
				else cnt++;
		if(cnt>maxn)ans[p]=sta,maxn=cnt;
		return;
	}for(int i=x+1;i<=n;i++)
		sta.push_back(i),dfs(i,dep+1,maxn),sta.pop_back();
}
void starmap(int nn,int mm,int kk,int pp,vector<int> u,vector<int> v){
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)mp[i][j]=0;
	for(int i=1;i<=p;i++)ans[i].clear();
	sta.clear();
	n=nn,m=mm,k=kk,p=1;
	for(int i=0;i<m;i++)
		mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
	for(p=1;p<=pp;p++){
		int maxn=0; dfs(0,0,maxn),m+=maxn;
		if(!maxn){
			report(m);
			for(int j=1;j<p;j++)invert(ans[j]);
			return;
		}else {
			for(int i=0;i<k;i++)
				for(int j=0;j<k;j++)if(i!=j)
					mp[ans[p][i]][ans[p][j]]^=1;
		}
	}report(m);
	for(int j=1;j<=p;j++)invert(ans[j]);
}void init(int c,int t){
	C=c; return;
}
